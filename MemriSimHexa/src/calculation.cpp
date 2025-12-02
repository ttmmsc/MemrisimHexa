#include"setting.h"

double Calculate_distance(POT& a, POT& b)	//distance between a and b
{
	double x = min(abs(b.x - a.x), abs(b.x - a.x + para.BOX_X), abs(a.x - b.x + para.BOX_X));
	double y = min(abs(b.y - a.y), abs(b.y - a.y + para.BOX_Y), abs(a.y - b.y + para.BOX_Y));
	double z = abs(b.z - a.z);
	return sqrt(x*x + y * y + z * z);
}

int Calculate_distance2(POT& a, POT& b)		//square of distance between a and b
{
	int x = min(abs(b.x - a.x), abs(b.x - a.x + para.BOX_X), abs(a.x - b.x + para.BOX_X));
	int y = min(abs(b.y - a.y), abs(b.y - a.y + para.BOX_Y), abs(a.y - b.y + para.BOX_Y));
	int z = abs(b.z - a.z);
	return x * x + y * y + z * z;
}

int Compress_id(int i, int j, int k)
{
	i = (i + para.BOX_X) % para.BOX_X;
	j = (j + para.BOX_Y) % para.BOX_Y;
	return i + j * para.BOX_X + k * para.BOX_X * para.BOX_Y;
}

void Calculate_elecfield()
{
	double alpha = 1. / para.ep_ratio;

	//homogeneous part
	for (int i = 0; i < para.BOX_X; i++) for (int j = 0; j < para.BOX_Y; j++) for (int k = 0; k < para.BOX_Z; k++)
	{
		double L = global.resistance_length[i][j];
		double temp_V = para.volt_ratio * global.volt *(L) / (L + para.extra_resistance_length);

		if (global.pot[i][j][k].status_Vo == -1)
		{
			double l1 = (double)k + 1;
			double l2 = (double)para.BOX_Z - k;
			for (int t = 0; t < para.BOX_Z; ++t)
			{
				if (t < k) global.pot[i][j][t].potential = temp_V * ((double)t + 1) * alpha / (l1 * alpha + l2);
				else global.pot[i][j][t].potential = temp_V * l1 * alpha / (l1 * alpha + l2) + temp_V * (double)(t - k) / (l1 * alpha + l2);
			}
			break;
		}
		if (k == para.BOX_Z - 1)
		{
			for (int t = 0; t < para.BOX_Z; t++)
			{
				// Apply interface layer potential distribution if enabled
				if (para.interface_enable > 0.5)
				{
					// Calculate equivalent capacitance for voltage divider
					// C = epsilon * A / d, so V_i = V_total * (1/C_i) / sum(1/C_j)
					double C_interface1 = para.interface_K1 / para.interface_thickness1;
					double C_interface2 = para.interface_K2 / para.interface_thickness2;
					double C_bulk = para.K / (para.BOX_Z - para.interface_thickness1 - para.interface_thickness2);

					double inv_C_total = 1.0/C_interface2 + 1.0/C_bulk + 1.0/C_interface1;
					double V_interface2 = temp_V / (C_interface2 * inv_C_total);
					double V_bulk = temp_V / (C_bulk * inv_C_total);
					double V_interface1 = temp_V / (C_interface1 * inv_C_total);

					// Apply potential distribution with interface layers
					if (t < para.interface_thickness2)
					{
						// Bottom interface layer
						global.pot[i][j][t].potential = V_interface2 * ((double)t + 1) / (para.interface_thickness2 + 1);
					}
					else if (t >= para.BOX_Z - para.interface_thickness1)
					{
						// Top interface layer
						double t_local = t - (para.BOX_Z - para.interface_thickness1) + 1;
						global.pot[i][j][t].potential = V_interface2 + V_bulk + V_interface1 * t_local / (para.interface_thickness1 + 1);
					}
					else
					{
						// Bulk oxide region
						double t_local = t - para.interface_thickness2 + 1;
						double bulk_thickness = para.BOX_Z - para.interface_thickness1 - para.interface_thickness2;
						global.pot[i][j][t].potential = V_interface2 + V_bulk * t_local / (bulk_thickness + 1);
					}
				}
				else
				{
					// Original potential distribution (no interface layer)
					global.pot[i][j][t].potential = temp_V * (double)(t + 1) / (double)(para.BOX_Z + 1);
				}
			}
		}
	}

	//nonhomogeneous part
	for (int i = 0; i < para.BOX_X; i++) for (int j = 0; j < para.BOX_Y; j++) for (int k = 0; k < para.BOX_Z; k++)
	{
		double L = global.resistance_length[i][j];
		double temp_V = para.volt_ratio * global.volt*(L) / (L + para.extra_resistance_length);
		if (global.pot[i][j][k].status_Vo == -1&&k!=0)
		{
			for (int ii = 0; ii < para.BOX_X; ii++) for (int jj = 0; jj < para.BOX_Y; jj++) for (int kk = 0; kk < para.BOX_Z; kk++)
				if (global.pot[ii][jj][kk].status_Vo != -1)
				{
					global.pot[ii][jj][kk].potential += (global.stage > 2 ? -1. : 1.)*1e-1*temp_V / 4. / cons.PI / ((double)k + 1.) / Calculate_distance(global.pot[i][j][k], global.pot[ii][jj][kk]);
				}
		}
		k = para.BOX_Z;
	}
	
	//calculate field strength
	for (int i = 0; i < para.BOX_X; ++i) for (int j = 0; j < para.BOX_Y; ++j) for (int k = 0; k < para.BOX_Z; ++k)
	{
		double L = global.resistance_length[i][j];
		double temp_V = para.volt_ratio * global.volt *(L) / (L + para.extra_resistance_length);
		if (k == 0)
		{
			global.pot[i][j][k].field_strength[0] = (global.pot[(i + 1 + para.BOX_X) % para.BOX_X][j][k].potential - global.pot[(i - 1 + para.BOX_X) % para.BOX_X][j][k].potential)/para.a0;
			global.pot[i][j][k].field_strength[1] = (global.pot[i][(j + 1 + para.BOX_Y) % para.BOX_Y][k].potential - global.pot[i][(j - 1 + para.BOX_Y) % para.BOX_Y][k].potential) / para.a0;
			global.pot[i][j][k].field_strength[2] = (global.pot[i][j][k + 1].potential) / para.a0;
		}
		else if (k == para.BOX_Z - 1)
		{
			global.pot[i][j][k].field_strength[0] = (global.pot[(i + 1 + para.BOX_X) % para.BOX_X][j][k].potential - global.pot[(i - 1 + para.BOX_X) % para.BOX_X][j][k].potential) / para.a0;
			global.pot[i][j][k].field_strength[1] = (global.pot[i][(j + 1 + para.BOX_Y) % para.BOX_Y][k].potential - global.pot[i][(j - 1 + para.BOX_Y) % para.BOX_Y][k].potential) / para.a0;
			global.pot[i][j][k].field_strength[2] = (temp_V - global.pot[i][j][k - 1].potential) / para.a0;
		}
		else
		{
			global.pot[i][j][k].field_strength[0] = (global.pot[(i + 1 + para.BOX_X) % para.BOX_X][j][k].potential - global.pot[(i - 1 + para.BOX_X) % para.BOX_X][j][k].potential) / para.a0;
			global.pot[i][j][k].field_strength[1] = (global.pot[i][(j + 1 + para.BOX_Y) % para.BOX_Y][k].potential - global.pot[i][(j - 1 + para.BOX_Y) % para.BOX_Y][k].potential) / para.a0;
			global.pot[i][j][k].field_strength[2] = (global.pot[i][j][k + 1].potential - global.pot[i][j][k - 1].potential) / para.a0;
		}
		global.pot[i][j][k].field_strength_s = sqrt(global.pot[i][j][k].field_strength[0] * global.pot[i][j][k].field_strength[0]
			+ global.pot[i][j][k].field_strength[1] * global.pot[i][j][k].field_strength[1]
			+ global.pot[i][j][k].field_strength[2] * global.pot[i][j][k].field_strength[2]);
	}
}

void Calculate_temperature()
{
	double c = para.c_p;
	double rho = para.rho;
	double kappa = para.kappa;
	std::vector<std::vector<std::vector<double>>> temp(para.BOX_X, std::vector<std::vector<double>>(para.BOX_Y, std::vector<double>(para.BOX_Z, 0)));

	int cnt = 0;
	double dt = global.step_time;
	double total_t = 0;
	while(total_t<global.step_time)
	{
		std::vector<double> x(para.BOX_SIZE, 0);
		std::vector<std::vector<double>> A(para.BOX_SIZE, std::vector<double>(para.BOX_SIZE, 0));
		std::vector<double> b(para.BOX_SIZE, 0);

		for (int i = 0; i < para.BOX_X; i++) for (int j = 0; j < para.BOX_Y; j++) for (int k = 0; k < para.BOX_Z; k++)
		{
			x[i + j * para.BOX_X + k * para.BOX_X * para.BOX_Y] = global.pot[i][j][k].T;
			int id = i + j * para.BOX_X + k * para.BOX_X * para.BOX_Y;
			b[id] = para.a0 * para.a0 * global.J_line[i][j] * global.pot[i][j][k].field_strength[2] / kappa;
			A[id][id] = 6;
			A[id][Compress_id(i - 1, j, k)] = -1;
			A[id][Compress_id(i + 1, j, k)] = -1;
			A[id][Compress_id(i, j - 1, k)] = -1;
			A[id][Compress_id(i, j + 1, k)] = -1;
			if (k > 0) A[id][Compress_id(i, j, k - 1)] = -1;
			else b[id] += 300;
			if (k < para.BOX_Z - 1) A[id][Compress_id(i, j, k + 1)] = -1;
			else b[id] += 300;
		}

		Conjugate_Gradient(A, x, b);

		for (int i = 0; i < para.BOX_X; i++) for (int j = 0; j < para.BOX_Y; j++) for (int k = 0; k < para.BOX_Z; k++)
			global.pot[i][j][k].T = x[i + j * para.BOX_X + k * para.BOX_X * para.BOX_Y];
		total_t += dt;

		++cnt;
		if (cnt >= 1e5)
		{
			std::cout << "Calculate tempreture stop"<<std::endl;
			break;
		}
	}
}

int Calculater_surface_number(POT& a)	//number of suface increased
{
	int n = 0;
	for (int i = 0; i < para.BOX_X; ++i) for (int j = 0; j < para.BOX_Y; ++j) for (int k = 0; k < para.BOX_Z; ++k)
	{
		if (global.pot[i][j][k].status_Vo == 0 && (If_Near_Edge(i, j, k) % 2))
		{
			++n;
		}
	}
	return n;
}

double Calculate_Rate(EVENT& e)		//calculate event rate
{
	if (e.event_type == 1)
	{
		if (global.stage >= 3) return 0;
		if (global.If_through&&global.stage >= 2) return 0;
		POT* atom1 = &global.pot[e.id[0][0]][e.id[0][1]][e.id[0][2]];
		POT* atom2 = &global.pot[e.id[0][0]][e.id[0][1]][e.id[0][2] + 1];
		double E_b1 = para.E_b1;
		double F = atom1->field_strength[2];
		e.rate = para.niu_0 * exp(-E_b1 / (cons.k_e * para.T)) * 2 * sinh(para.gamma*F);
		if (isinf(e.rate)) e.rate = para.niu_0;
		if (para.gamma * F > E_b1 / (cons.k_e * para.T))
			e.rate = para.niu_0;
		return 1;
	}
	else if (e.event_type == 2)
	{
		if (global.stage <= 2) return 0;
		POT* atom1 = &global.pot[e.id[0][0]][e.id[0][1]][e.id[0][2]];
		//double F = global.V_a / (e.id[0][2] + 1.) / para.a0;
		double F = atom1->field_strength[2];
		double E_b2 = para.E_b2;
		double pp = para.niu_0 * exp(-E_b2 / (cons.k_e* para.T)) * 2 * sinh(para.gamma * F);
		if (para.gamma * F > E_b2 / (cons.k_e * para.T))
			pp = para.niu_0;
		e.rate = pp;
	}
	else if (e.event_type == 3)
	{
		if (e.id[0][2] == 0)
		{
			e.rate = 0;
			return 3;
		}

		POT* atom1 = &global.pot[e.id[0][0]][e.id[0][1]][e.id[0][2]];
		POT* atom2 = &global.pot[e.id[1][0]][e.id[1][1]][e.id[1][2]];

		//bond energy
		double n1 = 0, n2 = 0;
		for (int i = 1; i < 26; ++i)
			n1 += atom1->neighbor_num[i] / pow((double)i, 3.);
		for (int i = 1; i < 26; ++i)
			n2 += atom2->neighbor_num[i] / pow((double)i, 3.);
		int dis2 = Calculate_distance2(*atom1, *atom2);
		n2 -= 1. / pow((double)dis2, 3.);
		double n = n2 - n1;
		if (n < 1e-10) n = 0;

		//suface energy
		int sur1 = Calculater_surface_number(*atom1);
		atom1->status_Vo = 0;
		atom2->status_Vo = -1;
		int sur2 = Calculater_surface_number(*atom2);
		atom2->status_Vo = 0;
		atom1->status_Vo = -1;
		int ds = sur1 - sur2;

		//field energy
		double potential1 = atom1->potential;
		double potential2 = atom2->potential;
		double dis = Calculate_distance(*atom1, *atom2);
		double F = (potential2 - potential1) / dis / para.a0;
		double deltap = potential2 - potential1;

		double alpha1 = para.alpha1;
		double alpha2 = para.alpha2;
		double alpha3 = para.alpha3;
		double E_b = para.E_b3;
		e.rate = para.niu_0 * exp(-(E_b) / (cons.k_e * atom1->T)) * 2 * sinh(alpha1 * ds + alpha2 * n + alpha3 * deltap);
		if (isinf(e.rate))
			std::cout << "event 3 inf";
		return 3;
	}
	else
	{
		std::cout << "global.event type error"; 
		return -1;
	}
	return -2;
}

double Calculate_Schottky_Emission(double V)
{
	double A = 120 * 0.1;
	double phi = 1.;
	double k = para.K;
	double E = V / para.a0;
	double J = A * para.T*para.T*exp(-max(0, (phi - sqrt(E*cons.q / 4 / cons.PI / k / cons.Epsilon0))) / para.kT_e);
	return J;
}

double Calculate_Fowler_Nordheim_Tunneling(double V)
{
	double phi = .5;
	double E = V / para.a0 / ((double)para.BOX_Z - global.filament_length + 1.);
	double J = cons.q * cons.q*E*E / 8 / cons.PI / cons.h / phi
		* exp(-8 * cons.PI*sqrt(2 * cons.q*para.m_star) / 3 / cons.h / E * pow(phi, 1.5));
	return J;
}

double Calculate_Direct_Tunneling(double V)
{
	double epsilon = para.K* cons.Epsilon0;
	double phi = .5;
	double part1 = cons.q * cons.q / 8 / cons.PI / cons.h / epsilon / phi;
	double part2 = 0;
	double a = -8 * cons.PI*sqrt(2 * para.m_star*cons.q*phi) / 3 / cons.h * 3 * (para.BOX_Z - global.filament_length + 1)*para.a0 / 2;
	double J = exp(-8 * cons.PI*sqrt(2 * para.m_star*cons.q*phi) / 3 / cons.h * 3 * (para.BOX_Z - global.filament_length + 1)*para.a0 / 2);
	return J;
}

double Calculate_Poole_Frenkel_Emission(double E)
{
	double miu = para.miu;
	double n = para.N_c;
	double phi = para.trap_barrier;
	double epsilon = para.K * cons.Epsilon0;
	double J = cons.q * miu*n*E*exp(-(phi - sqrt(cons.q*E / cons.PI / epsilon)) / para.kT_e);
	return J;
}

double Calculate_Hopping_Conduction(double V)
{
	double a = para.a0;
	double n = 1 / para.a0 / para.a0 / para.a0;
	double F = V / para.a0 / ((double)para.BOX_Z - global.filament_length + 1.);
	double E_a = 0.5;
	double J = cons.q * a*n*para.niu_0*exp(-(E_a - a * F) / para.kT_e);
	return J;
}

double Calculate_Elec_Tunelling(double _l, double _deltaV, double _phi)
{
	double t = 100;
	double pre = 4. * cons.PI * para.m_star * cons.q / cons.h / cons.h / cons.h;
	_deltaV = _deltaV * cons.q;
	_phi = _phi * cons.q;
	double _A = 4. * cons.PI * sqrt(2. * para.m_star) / cons.h;

	double a2 = -cons.h * cons.h / 4 / cons.PI / para.m_star / para.a0 / para.a0+ _deltaV;
	double b2 = _deltaV;
	double delta2 = (b2 - a2) / t / 20;
	double sum2 = 0;
	a2 += delta2 / 2;
	while (a2 < b2)
	{
		double tt = 1.;
		double epsilon = para.K * cons.Epsilon0;
		double Vbi = max(0, _phi / cons.q + _deltaV / cons.q);
		double xd = _l * para.a0;
		double theta = Vbi / pow(xd, tt);
		double a3 = 0, b3 = xd;
		double delta3 = (b3 - a3) / t;
		a3 += delta3 / 2;
		double sum3 = 0;
		double E = a2;
		while (a3 < b3)
		{
			if (cons.q * theta * pow((xd - a3), tt) - E >= 0 && xd >= a3)
				sum3 += delta3 * sqrt(cons.q * theta * pow((xd - a3), tt) - E);
			a3 += delta3;
		}
		sum2 += exp(-_A * sum3) * delta2;
		a2 += delta2;
	}
	return pre * _deltaV * sum2;
}

double RLC_modification(double R, double L, double C, double t, double pulse_time)
{
	if (t < 0) return 0;
	double delta = R / 2 / L, omega = 1 / sqrt(L * C);
	double res = 0;
	double dt = 1 / omega / 100;
	double m = omega / (delta * delta + omega * omega);
	if (t < pulse_time) pulse_time = t;
	double a = 0, b = pulse_time;
	double dx = (b - a) / 100;
	a += dx / 2;
	while (a < b)
	{
		res += dx * exp(-delta * (t - a)) * sin(omega * (t - a));
		a += dx;
	}
	return res / m;
}

double Calculate_Current()		//calculate current
{
	//some approximation
	double phi = 0;
	double extra_length = 0;
	double interface_barrier = 0;
	double interface_thickness = 0;

	if (global.stage <= 2)
	{
		phi = para.phi_sb1;
		if (para.interface_enable > 0.5)
		{
			interface_barrier = para.interface_barrier1;
			interface_thickness = para.interface_thickness1;
		}
	}
	else
	{
		phi = para.phi_sb2;
		if (para.interface_enable > 0.5)
		{
			interface_barrier = para.interface_barrier2;
			interface_thickness = para.interface_thickness2;
		}
	}
	global.V_a = para.volt_ratio*global.volt;

	// Apply interface layer effects
	double effective_phi = phi + interface_barrier;
	double effective_extra_length = para.extra_resistance_length;

	if (para.interface_enable > 0.5)
	{
		// Add interface layer resistance based on its properties
		// R_interface = d / (sigma * A), where sigma depends on trap density
		double interface_conductivity_ratio = para.interface_trap_density1 / para.N_c;
		effective_extra_length += interface_thickness * (1.0 / interface_conductivity_ratio);

		// Add variability to interface barrier
		double variability_factor = 1.0 + para.interface_variability * (Ex_random() - 0.5) * 2.0;
		effective_phi *= variability_factor;
	}

	double current_tunnel = 0;
	double current_pf = 0;
	for (int i = 0; i < para.BOX_X; ++i) for (int j = 0; j < para.BOX_Y; ++j)
	{
		double L = global.gap_length[i][j];

		// Calculate tunneling current with interface barrier
		double effective_gap = L;
		if (para.interface_enable > 0.5)
		{
			effective_gap += interface_thickness;
		}

		double J_T = Calculate_Elec_Tunelling(effective_gap, para.volt_ratio * global.volt, effective_phi);
		double J_P = Calculate_Poole_Frenkel_Emission(para.ep_ratio * para.volt_ratio * global.volt / (L + effective_extra_length + 1e-3) / para.a0);

		current_tunnel += para.a0 * para.a0 * J_T;
		current_pf += para.a0 * para.a0 * J_P;
		global.J_line[i][j] = J_T * J_P / (J_T + J_P);
		if (J_T == 0 || J_P == 0) global.J_line[i][j] = 0;
	}
	if (global.volt <= 0) {
		return 0;
	}
	return current_tunnel * current_pf / (current_tunnel + current_pf);
}
