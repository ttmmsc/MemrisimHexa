#include"setting.h"

void read_in()
{
	std::ifstream in("PARA");
	if (!in)
	{
		std::cout << "PARA FILE ERROR!!!" << std::endl;
		exit(0);
		return;
	}
	std::string a;
	double b;
	while (in >> a)
	{
		if (a.empty()) continue;
		if (a[0] == '#')
		{
			in.seekg(-1,std::ios::cur);
			getline(in, a);
			continue;
		}
		in >> b;
		if (a == "BOX_X") para.BOX_X = (int)b;
		else if (a == "BOX_Y") para.BOX_Y = (int)b;
		else if (a == "BOX_Z") para.BOX_Z = (int)b;
		else if (a == "niu_0") para.niu_0 = b;
		else if (a == "time_limit") para.time_limit = b;
		else if (a == "original_vacancy") para.original_vacancy = (int)b;
		else if (a == "T") para.T = b;
		else if (a == "sweep_rate") para.sweep_rate = b;
		else if (a == "a0") para.a0 = b;
		else if (a == "K") para.K = b;
		else if (a == "p0") para.p0 = b * 3.33564e-30;
		else if (a == "N_c") para.N_c = b;
		else if (a == "miu") para.miu = b;
		else if (a == "m_star") para.m_star = b * cons.m0;
		else if (a == "kappa") para.kappa = b;
		else if (a == "phi_sb1") para.phi_sb1 = b;
		else if (a == "phi_sb2") para.phi_sb2 = b;
		else if (a == "trap_barrier") para.trap_barrier = b;
		else if (a == "E_b1") para.E_b1 = b;
		else if (a == "E_b2") para.E_b2 = b;
		else if (a == "E_b3") para.E_b3 = b;
		else if (a == "ep_ratio") para.ep_ratio = b;
		else if (a == "extra_resistance_length") para.extra_resistance_length = b;
		else if (a == "extra_tunnel_length") para.extra_tunnel_length = b;
		else if (a == "compliance_current") para.compliance_current = b;
		else if (a == "alpha1") para.alpha1 = b;
		else if (a == "alpha2") para.alpha2 = b;
		else if (a == "alpha3") para.alpha3 = b;
		else if (a == "beta") para.beta = b;
		else if (a == "reset_filament_min") para.reset_filament_min = b;
		else if (a == "set_filament_max") para.set_filament_max = b;
		else if (a == "init_filament_length") para.init_filament_length = b;
		else if (a == "RLC_R") para.RLC_R = b;
		else if (a == "RLC_L") para.RLC_L = b;
		else if (a == "RLC_C") para.RLC_C = b;
		else if (a == "external_resistance") para.external_resistance = b;
		else if (a == "volt_ratio") para.volt_ratio = b;
		else if (a == "filament_size1") para.filament_size1 = b;
		else if (a == "filament_size2") para.filament_size2 = b;
		else if (a == "NUM_LAYERS") para.num_layers_declared = (int)b;
		else if (a.rfind("LAYER", 0) == 0 && a.find('_') != std::string::npos)
		{
			size_t sep = a.find('_');
			int idx = std::stoi(a.substr(5, sep - 5)) - 1;	//LAYER1 -> index 0
			std::string field = a.substr(sep + 1);
			if (idx < 0)
			{
				std::cout << "WARNING: LAYER INDEX MUST BE >= 1" << std::endl;
			}
			else
			{
				if ((size_t)idx >= para.layers.size()) para.layers.resize(idx + 1);
				if (field == "THICK") para.layers[idx].thickness = (int)b;
				else if (field == "K") para.layers[idx].K = b;
				else if (field == "p0") para.layers[idx].p0 = b * 3.33564e-30;
				else if (field == "E_b1") para.layers[idx].E_b1 = b;
				else if (field == "E_b2") para.layers[idx].E_b2 = b;
				else if (field == "E_b3") para.layers[idx].E_b3 = b;
				else std::cout << "WARNING: PARA DATA NOT READ" << std::endl;
			}
		}
		else std::cout << "WARNING: PARA DATA NOT READ" << std::endl;
		in.seekg(-1, std::ios::cur);
		getline(in, a);
	}
	in.close();
}