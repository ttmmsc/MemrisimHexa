#pragma once
struct CONSTANT
{
	//physic constant
	double Epsilon0 = 8.854187817e-12;		//vacuum permittivity
	double k_e = 1.380649e-4 / 1.6;		//Boltzmann constant
	double k = 1.380649e-23;
	double h = 6.62607015e-34;		//Planck constant
	double m0 = 9.10956e-31;		//electron mass
	double q = 1.6e-19;			//electron charge
	double PI = 3.141592654;

	//system setting
	int max_neighbor_distance = 6;
};
constexpr CONSTANT cons;

struct PARAMETER
{
	//model parameter
	int BOX_X = 10;
	int BOX_Y = 10;
	int BOX_Z = 30; //0->Z voltage increase
	int BOX_SIZE = BOX_X * BOX_Y * BOX_Z;
	double niu_0 = 1e12;
	double time_limit = 1e-3;

	//environment parameter
	int original_vacancy = 5;
	double T = 300;				//tempreture
	double kT_e = cons.k_e * T;
	double sweep_rate = 3;
	double N_c = 1e27;			//carrier concentration
	double ep_ratio = 1e-2;		//coefficient of Vb

	//material parameter
	double a0 = 5.411e-10;				//lattice constant
	double K = 25;						//dielectric constant
	double miu = 1.;					//carrier mobility
	double Epsilon = K * cons.Epsilon0; //permittivity
	double p0 = 7.92*3.33564e-30;		//dipole moment
	double gamma = p0 * (K + 2.) / 3. / cons.k / T;
	double m_star = .1 * cons.m0;		//electron effective mass
	double c_p = 200;						//heat capacity
	double rho = 9680;						//mass density
	double kappa = 1.1;					//thermal conductivity
	double phi_sb1 = 2.;				//schoktty barrier of top electrode
	double phi_sb2 = 2.;				//schoktty barrier of bottom electrode
	double trap_barrier = .1;			//trap barrier
	double E_b1 = 1.;					//formation barrier of oxygen vacancy
	double E_b2 = 1.4;					//recombination barrier of oxygen vacancy
	double E_b3 = 0.5;					//recombination barrier of oxygen vacancy
	double extra_resistance_length = 1.;			//extra length of interface1
	double extra_tunnel_length = 1.;

	//interface layer parameters (metal-oxide interface)
	double interface_enable = 0.;			//enable interface layer (0=disabled, 1=enabled)
	double interface_thickness1 = 1.;		//thickness of top interface layer (in lattice units)
	double interface_thickness2 = 1.;		//thickness of bottom interface layer (in lattice units)
	double interface_K1 = 10.;				//dielectric constant of top interface layer
	double interface_K2 = 10.;				//dielectric constant of bottom interface layer
	double interface_trap_density1 = 1e26;	//trap density in top interface layer (m-3)
	double interface_trap_density2 = 1e26;	//trap density in bottom interface layer (m-3)
	double interface_barrier1 = 0.5;		//additional barrier height at top interface (eV)
	double interface_barrier2 = 0.5;		//additional barrier height at bottom interface (eV)
	double interface_defect_energy = 0.1;	//interface defect formation energy (eV)
	double interface_variability = 0.0;		//interface variability factor (0-1)

	//event parameter
	double alpha1 = 0;
	double alpha2 = 1e1;
	double alpha3 = 0;
	double beta = 1;

	//other parameter
	double compliance_current = 1e100;
	double reset_filament_min = -1;
	double set_filament_max = 1e100;
	double init_filament_length = 0;
	double RLC_R = 5e3;
	double RLC_L = 1e-4;
	double RLC_C = 1e-10;
	double external_resistance = 1e3;
	double volt_ratio = 1.;

	double filament_size1 = 3;
	double filament_size2 = 3;
};
extern PARAMETER para;