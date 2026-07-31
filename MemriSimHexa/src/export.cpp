#include"setting.h"

void Export_pos(std::string name)		//export structure
{
	int timestep = global.Export_time;
	++global.Export_time;
	if (global.Export_time >= 1e8) global.Export_time -= (int)1e8;
	double CUB[3][3] = {
		1,0,0,
		0,1,0,
		0,0,1
	};
	std::ofstream out(name, std::ios::app);
	out << "ITEM: TIMESTEP" << std::endl;
	out << timestep << std::endl;
	out << "ITEM: NUMBER OF ATOMS" << std::endl;
	int atom__num = 0;
	for (int k = 0; k < para.BOX_Z; k++)
		for (int j = 0; j < para.BOX_Y; j++)
			for (int i = 0; i < para.BOX_X; i++)
			{
				atom__num++;
			}
	out << atom__num << std::endl;
	out << "ITEM: BOX BOUNDS pp pp pp" << std::endl;
	out << "0 " << para.BOX_X * CUB[0][0] << std::endl;
	out << "0 " << para.BOX_Y * CUB[1][1] << std::endl;
	out << "0 " << para.BOX_Z * CUB[2][2] << std::endl;
	out << "ITEM: ATOMS id type x y z potential field tempereture neighbor_num layer_id" << std::endl;
	atom__num = 1;
	for (int k = 0; k < para.BOX_Z; k++) for (int j = 0; j < para.BOX_Y; j++) for (int i = 0; i < para.BOX_X; i++)
	{
		out << atom__num << "  "
			<< global.pot[i][j][k].status_Vo << "  "
			<< global.pot[i][j][k].x * CUB[0][0] + global.pot[i][j][k].y * CUB[0][1] + global.pot[i][j][k].z * CUB[0][2] << "  "
			<< global.pot[i][j][k].x * CUB[1][0] + global.pot[i][j][k].y * CUB[1][1] + global.pot[i][j][k].z * CUB[1][2] << "  "
			<< global.pot[i][j][k].x * CUB[2][0] + global.pot[i][j][k].y * CUB[2][1] + global.pot[i][j][k].z * CUB[2][2] << "  "
			<< global.pot[i][j][k].potential << "  "
			<< para.gamma * global.pot[i][j][k].field_strength[2] << "  "
			<< global.pot[i][j][k].T << "  "
			<< global.pot[i][j][k].neighbor_num[1] << "  "
			<< global.pot[i][j][k].layer_id << "  "
			<< std::endl;
		atom__num++;
	}
	out.close();
}

void Export_iv(double time, double volt, double current, std::string name)	//export time volt current
{
	std::ofstream out(name, std::ios::app);
	out << time << "\t" << volt << "\t" << current << std::endl;
	out.close();
}

void Export_POT(std::string name)
{
	std::ofstream out(name, std::ios::trunc);
	bool multilayer = !para.layers.empty();
	for (int i = 0; i < para.BOX_X; ++i) for (int j = 0; j < para.BOX_Y; ++j) for (int k = 0; k < para.BOX_Z; ++k)
	{
		out << global.pot[i][j][k].potential << "\t" << global.pot[i][j][k].status_Vo;
		if (multilayer) out << "\t" << global.pot[i][j][k].layer_id;
		out << std::endl;
	}
	out.close();
}

void Read_POT(std::string name)
{
	std::ifstream in(name);
	bool multilayer = !para.layers.empty();
	for (int i = 0; i < para.BOX_X; ++i) for (int j = 0; j < para.BOX_Y; ++j) for (int k = 0; k < para.BOX_Z; ++k)
	{
		in >> global.pot[i][j][k].potential;
		//if (global.pot[i][j][k].status_Vo == -1)
		//	global.pot[i][j][k].status_Vo = global.pot[i][j][k].status_Vo;
		in >> global.pot[i][j][k].status_Vo;
		if (multilayer) in >> global.pot[i][j][k].layer_id;
	}
	in.close();
}