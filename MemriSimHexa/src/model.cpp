#include"setting.h"

std::vector<std::vector<int>> edge_site;

void Global_init()
{
	//parameter read and init
	read_in();
	para.BOX_SIZE = para.BOX_X * para.BOX_Y * para.BOX_Z;
	para.kT_e = cons.k_e * para.T;
	para.Epsilon = para.K * cons.Epsilon0;
	para.gamma = para.p0 * (para.K + 2.) / 3. / cons.k / para.T;

	//multilayer validation and per-layer gamma
	if (!para.layers.empty())
	{
		if (para.num_layers_declared > 0 && (size_t)para.num_layers_declared != para.layers.size())
		{
			std::cout << "PARA FILE ERROR: NUM_LAYERS does not match the number of LAYER* blocks provided!!!" << std::endl;
			exit(0);
		}
		int thickness_sum = 0;
		for (auto& l : para.layers)
		{
			thickness_sum += l.thickness;
			l.gamma = l.p0 * (l.K + 2.) / 3. / cons.k / para.T;
		}
		if (thickness_sum != para.BOX_Z)
		{
			std::cout << "PARA FILE ERROR: sum of LAYER*_THICK does not equal BOX_Z!!!" << std::endl;
			exit(0);
		}
	}

	//global variable init
	global.pot.resize(para.BOX_X);
	global.J_line.resize(para.BOX_X);
	global.gap_length.resize(para.BOX_X);
	global.resistance_length.resize(para.BOX_X);
	for (int i = 0; i < para.BOX_X; ++i)
	{
		global.pot[i].resize(para.BOX_Y);
		global.J_line[i].resize(para.BOX_Y);
		global.gap_length[i].resize(para.BOX_Y);
		global.resistance_length[i].resize(para.BOX_Y);
		for (int j = 0; j < para.BOX_Y; ++j)
		{
			global.pot[i][j].resize(para.BOX_Z);
		}
	}
	for (int i = 0; i < para.BOX_X; ++i) for (int j = 0; j < para.BOX_Y; ++j) for (int k = 0; k < para.BOX_Z; ++k)
	{
		global.pot[i][j][k].x = i; global.pot[i][j][k].y = j; global.pot[i][j][k].z = k;
	}
	if (!para.layers.empty())
	{
		//assign layer_id by cumulative thickness, layer 0 nearest z=0 (top electrode side)
		std::vector<int> layer_of_z(para.BOX_Z, -1);
		int z = 0;
		for (size_t l = 0; l < para.layers.size(); ++l)
			for (int t = 0; t < para.layers[l].thickness && z < para.BOX_Z; ++t, ++z)
				layer_of_z[z] = (int)l;
		for (int i = 0; i < para.BOX_X; ++i) for (int j = 0; j < para.BOX_Y; ++j) for (int k = 0; k < para.BOX_Z; ++k)
			global.pot[i][j][k].layer_id = layer_of_z[k];
	}
	for (int i = para.BOX_X / 2 - (int)(para.filament_size1/2); i < para.BOX_X / 2 + (int)para.filament_size1 / 2; ++i) for (int j = para.BOX_Y / 2 - (int)(para.filament_size2 / 2); j < para.BOX_Y / 2 + (int)(para.filament_size2 / 2); ++j) for (int k = 0; k < para.init_filament_length; ++k)
		if (In_Box(i, j, para.BOX_Z - 1 - k))
			global.pot[i][j][para.BOX_Z - 1 - k].status_Vo = -1;
}

void Reverse_id()		//mirror reverse along z
{
	for (int k = 0; k < para.BOX_Z / 2; k++)
		for (int j = 0; j < para.BOX_Y; j++)
			for (int i = 0; i < para.BOX_X; i++)
			{
				int z = para.BOX_Z;
				std::swap(global.pot[i][j][z - k - 1].status_Vo, global.pot[i][j][k].status_Vo);
				std::swap(global.pot[i][j][z - k - 1].layer_id, global.pot[i][j][k].layer_id);
			}
}

int If_Near_Edge(int i, int j, int k)  //whether near edge
{
	int edge = 0;
	int filament = 0;
	if (k == para.BOX_Z - 1)
	{
		edge = -2;
	}
	if (global.pot[(i + 1 + para.BOX_X) % para.BOX_X][j][k].status_Vo == -1)
	{
		filament = -1;
	}
	if (global.pot[(i - 1 + para.BOX_X) % para.BOX_X][j][k].status_Vo == -1)
	{
		filament = -1;
	}
	if (global.pot[i][(j + 1 + para.BOX_Y) % para.BOX_Y][k].status_Vo == -1)
	{
		filament = -1;
	}
	if (global.pot[i][(j - 1 + para.BOX_Y) % para.BOX_Y][k].status_Vo == -1)
	{
		filament = -1;
	}
	if (k < para.BOX_Z - 1 && global.pot[i][j][k + 1].status_Vo == -1)
	{
		filament = -1;
	}
	if (k > 0 && global.pot[i][j][k - 1].status_Vo == -1)
	{
		filament = -1;
	}
	return edge + filament;
}

void Add_Vo(int num, int k_min, int k_max)	//add random oxygen vacancy
{
	for (int t = 0; t < num; t++)
	{
		int num = 0;
		for (int i = 0; i < para.BOX_X; i++)
			for (int j = 0; j < para.BOX_Y; j++)
				for (int k = k_min; k <= k_max; k++)
				{
					if (global.pot[i][j][k].status_Vo == 0)
						num++;
				}
		int id = (int)(Ex_random() * num) + 1;
		if (id > num) id--;
		num = 0;
		for (int i = 0; i < para.BOX_X; i++)
			for (int j = 0; j < para.BOX_Y; j++)
				for (int k = k_min; k <= k_max; k++)
				{
					if (global.pot[i][j][k].status_Vo == 0)
						num++;
					if (num == id)
					{
						global.pot[i][j][k].status_Vo = 1;
					}
				}
	}
}

int Search_edge()	//confirm edge sites, calculate Vo number and filament length
{
	for (int k = para.BOX_Z - 2; k >= 0; k--)
		for (int i = 0; i < para.BOX_X; i++)
			for (int j = 0; j < para.BOX_Y; j++)
				if (global.pot[i][j][k].status_Vo == -1 && (global.pot[i][j][k + 1].status_Vo != -1))
				{
					for (int t = para.BOX_Z - 1; t > k; t--)
					{
						if (global.pot[i][j][t].status_Vo != -1)
						{
							std::swap(global.pot[i][j][t].status_Vo, global.pot[i][j][k].status_Vo);
						}
					}
				}
	global.filament_length = 0;
	for (int k = 0; k < para.BOX_Z; k++)
		for (int i = 0; i < para.BOX_X; i++)
			for (int j = 0; j < para.BOX_Y; j++)
				if (global.pot[i][j][k].status_Vo == -1)
				{
					global.surface.push_back({ i,j,k });
					global.Vo_number += 1;
					global.filament_length = max(global.filament_length, (double)para.BOX_Z - k);
					if (k == 0) global.If_through = 1;
				}
	return 1;
}

void Get_edge_site(std::vector<std::vector<int>>& edge_site)	//record edge sites
{
	edge_site.clear();
	for (int i = 0; i < para.BOX_X; ++i) for (int j = 0; j < para.BOX_Y; ++j) for (int k = 0; k < para.BOX_Z; ++k)
	{
		if ((k == para.BOX_Z - 1 || global.pot[i][j][k + 1].status_Vo == -1) && global.pot[i][j][k].status_Vo == 0)
			edge_site.push_back({ i,j,k });
	}
}

void Diffusion()
{
	//oxygen vacancy diffusion
	for (int i = 0; i < para.BOX_X; ++i) for (int j = 0; j < para.BOX_Y; ++j) for (int k = 0; k < para.BOX_Z; ++k)
	{
		int x = i, y = j, z = k;
		if (global.pot[x][y][z].status_Vo == 1)
		{
			while (1)
			{
				if (z == para.BOX_Z - 1 || If_Near_Edge(x, y, z))
				{
					global.pot[i][j][k].status_Vo = 0;
					global.pot[x][y][z].status_Vo = -1;
					return;
				}

				double sum = 0;
				std::vector<double> temp;
				int n[][3] = {
					{1,0,0},{-1,0,0},{0,1,0},{0,-1,0},{0,0,1},{0,1,1},{1,0,1},{1,1,1},{0,-1,1},{-1,0,1},{-1,1,1},{1,-1,1},{-1,-1,1}
				};
				for (auto t : n)
				{
					int tx = (x + t[0] + para.BOX_X) % para.BOX_X, ty = (y + t[1] + para.BOX_Y) % para.BOX_Y, tz = z + t[2];
					if (global.pot[tx][ty][tz].status_Vo == -1) continue;
					double Eb = .1;
					if (t[2] == 1) Eb += .5;
					double r = exp(-Eb / para.kT_e) * sinh(min(1e2, (global.pot[tx][ty][tz].potential - global.pot[x][y][z].potential) / para.kT_e));
					if (r <= 0)
						r = 0;
					sum += r;
					temp.push_back(r);
				}

				double a = Ex_random() * sum;
				for (int t = 0; t < temp.size(); ++t)
				{
					a -= temp[t];
					if (a <= 0)
					{
						x = (x + n[t][0] + para.BOX_X) % para.BOX_X;
						y = (y + n[t][1] + para.BOX_Y) % para.BOX_Y;
						z = z + n[t][2];
						break;
					}
				}
			}
		}
	}

	return;
}

void Cal_neighbor_num()		//record neighbor number
{
	int m = cons.max_neighbor_distance*cons.max_neighbor_distance;
	for (int i = 0; i < para.BOX_X; ++i) for (int j = 0; j < para.BOX_Y; ++j) for (int k = 0; k < para.BOX_Z; ++k) for (int t = 0; t < m; ++t)
	{
		global.pot[i][j][k].neighbor_num[t] = 0;
	}
	for (int i = 0; i < para.BOX_X; ++i) for (int j = 0; j < para.BOX_Y; ++j) for (int k = 0; k < para.BOX_Z; ++k)
	{
		if (global.pot[i][j][k].status_Vo == -1) for (int ii = 0; ii < para.BOX_X; ++ii) for (int jj = 0; jj < para.BOX_Y; ++jj) for (int kk = 0; kk < para.BOX_Z; ++kk)
		{
			int dis = Calculate_distance2(global.pot[i][j][k], global.pot[ii][jj][kk]);
			if (dis <= m)
			{
				global.pot[ii][jj][kk].neighbor_num[dis] += 1;
			}
		}
	}
}

void Set_gap_length()
{
	for (int i = 0; i < para.BOX_X; ++i) for (int j = 0; j < para.BOX_Y; ++j)
	{
		double L = para.extra_tunnel_length;
		double L2 = 1.;
		for (int k = 0; k < para.BOX_Z; ++k) if (global.pot[i][j][k].status_Vo != -1) {
			L += 1; L2 += 1;
		}
		global.gap_length[i][j] = max(1e-3, L);
		global.resistance_length[i][j] = max(1e-3, L2);
	}
}

bool In_Box(int i,int j,int k)
{
	if (i >= 0 && i < para.BOX_X && j >= 0 && j < para.BOX_Y && k >= 0 && k < para.BOX_Z)
		return 1;
	else 
		return 0;
}

void Init()
{
	//preparation
	global.event.clear();
	global.rate_sum = 0;
	global.If_through = 0;
	global.Vo_number = 0;
	global.surface.clear();

	Diffusion();
	Search_edge();
	Set_gap_length();
	Calculate_elecfield();
	Cal_neighbor_num();
	Get_edge_site(edge_site);
	
	//get event
	for (int i = 0; i < para.BOX_X; ++i) for (int j = 0; j < para.BOX_Y; ++j) for (int k = 0; k < para.BOX_Z; ++k)
	{
		if (k == 0 && global.pot[i][j][0].status_Vo == 0)
		{
			//formation
			EVENT a_event;
			a_event.event_type = 1;
			a_event.id[0][0] = i;
			a_event.id[0][1] = j;
			a_event.id[0][2] = k;
			a_event.id[1][0] = -1;
			a_event.id[1][1] = -1;
			a_event.id[1][2] = -1;
			Calculate_Rate(a_event);
			if (a_event.rate > 1e-20)
				global.event.push_back(a_event);
			if (std::isnan(a_event.rate))
				std::cout << "event 1 error";
		}
		if (global.pot[i][j][k].status_Vo == -1)
		{
			//recombination
			if (k == 0 || global.pot[i][j][k - 1].status_Vo == 0)
			{
				EVENT a_event;
				a_event.event_type = 2;
				a_event.id[0][0] = i;
				a_event.id[0][1] = j;
				a_event.id[0][2] = k;
				a_event.id[1][0] = -1;
				a_event.id[1][1] = -1;
				a_event.id[1][2] = -1;
				Calculate_Rate(a_event);
				if (a_event.rate > 1e-20)
					global.event.push_back(a_event);
				if (std::isnan(a_event.rate))
					std::cout << "event 2 error";
			}
			//diffusion
			if (k == 0 || global.pot[i][j][k - 1].status_Vo == 0) 
				for (auto s : edge_site)
			{
				if (s[2] - k == -1 && i == s[0] && j == s[1]) 
					continue;
				EVENT a_event;
				a_event.event_type = 3;
				a_event.id[0][0] = i;
				a_event.id[0][1] = j;
				a_event.id[0][2] = k;
				a_event.id[1][0] = s[0];
				a_event.id[1][1] = s[1];
				a_event.id[1][2] = s[2];
				Calculate_Rate(a_event);
				if (a_event.rate > 1e-20)
					global.event.push_back(a_event);
				if (std::isnan(a_event.rate))
					std::cout << "event 3 error";
			}
		}
	}
	for (int i = 0; i < global.event.size(); i++)
	{
		global.rate_sum += global.event[i].rate;
	}
}

int Select_and_execution()
{
	double r = Ex_random() * global.rate_sum;
	double rr = 0;
	int i = 0;
	for (i; i < global.event.size(); i++)
	{
		rr += global.event[i].rate;
		if (rr >= r)
		{
			break;
		}
	}
	if (i == global.event.size())
		i--;
	if (global.event[i].event_type == 1)
	{
		if (global.event[i].id[1][0] == -1)
		{
			global.pot[global.event[i].id[0][0]][global.event[i].id[0][1]][global.event[i].id[0][2]].status_Vo = 1;
			return 1;
		}
		return 0;
	}
	if (global.event[i].event_type == 3)
	{
		std::swap(global.pot[global.event[i].id[1][0]][global.event[i].id[1][1]][global.event[i].id[1][2]].status_Vo, global.pot[global.event[i].id[0][0]][global.event[i].id[0][1]][global.event[i].id[0][2]].status_Vo);
		return 3;
	}
	if (global.event[i].event_type == 2)
	{
		global.pot[global.event[i].id[0][0]][global.event[i].id[0][1]][global.event[i].id[0][2]].status_Vo = 0;
		return 2;
	}
	std::cout << "event excution error" << std::endl;
	return 0;
}

double Time_advancing()
{
	double r = Ex_random();
	return -log(r) / global.rate_sum;
}
