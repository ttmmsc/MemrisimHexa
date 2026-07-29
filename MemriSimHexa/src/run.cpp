#include"setting.h"
#include"run.h"

void RUN::get_settings()	//read settings from file
{
	//read IN
	std::ifstream in("IN");
	if (!in)
	{
		std::cout << "IN FILE ERROR!!!" << std::endl;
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
			in.seekg(-1, std::ios::cur);
			getline(in, a);
			continue;
		}
		in >> b;
		if (a == "OUT_POS") output_pos = (int)b;
		else if (a == "OUT_IV") output_iv = (int)b;
		else if (a == "SETV") std::get<1>(stage[0]) = b;
		else if (a == "RESETV") std::get<1>(stage[2]) = b;
		else if (a == "CYCLE") cycle = (int)b;
		else if (a == "MODE") mode = (int)b;
		else if (a == "PULSE_TIME") setting_time = b;
		else if (a == "WRITE") write = (int)b;
		else if (a == "READ") read = (int)b;
		else if (a == "CAL_T") cal_temperature = (int)b;
		else if (a == "init_V") init_V = b;
		in.seekg(-1, std::ios::cur);
		getline(in, a);
	}
	in.close();

	//set run parameter
	name_pos = "pos0.dat";
	name_iv = "IV0.dat";
	if (std::get<1>(stage[0]) > 0)
	{
		std::get<0>(stage[0]) = 1;
		std::get<0>(stage[1]) = 1;
	}
	else
	{
		std::get<0>(stage[0]) = 0;
		std::get<0>(stage[1]) = 0;
	}
	if (std::get<1>(stage[2]) > 0)
	{
		std::get<0>(stage[2]) = 1;
		std::get<0>(stage[3]) = 1;
	}
	else
	{
		std::get<0>(stage[2]) = 0;
		std::get<0>(stage[3]) = 0;
	}
	std::get<1>(stage[1]) = 0;
	std::get<1>(stage[3]) = 0;
}

void RUN::create_output_file()		//create output file
{
	if (output_pos)
	{
		std::string name_pos = "pos0.dat";
		std::ofstream out(name_pos, std::ios::trunc);
		out.close();
	}
	if (output_iv)
	{
		std::string name_time = "IV0.dat";
		std::ofstream out(name_time, std::ios::trunc);
		out << "time\t" << "volt\t" << "current" << std::endl;
		out.close();
	}
}

void RUN::run()		//program run
{
	get_settings();
	create_output_file();
	if (read)
	{
		Read_POT("final");
	}

	//IV cycle
	if (mode == 1)
	{
		double cycletime = 0;
		for (; cycle > 0; --cycle)
		{
			for (int i = 0; i < 4; ++i)
			{
				global.stage = i + 1;
				if (i == 2) Reverse_id();
				if (i % 2 == 0)
				{
					global.volt = init_V;
					cycletime = init_V / para.sweep_rate;
				}
				double export_t = 0;
				while (std::get<0>(stage[i]) && (i % 2 ? global.volt >= 0 : global.volt <= std::get<1>(stage[i])))
				{
					//kMC part
					Init();
					double _cur = Calculate_Current();
					if (global.stage <= 2) _cur = min(para.compliance_current, _cur);
					double dt = Time_advancing();
					double event_type = 0;
					if (dt > para.time_limit || std::isnan(dt) || (global.stage <= 2 && _cur >= para.compliance_current))
						dt = para.time_limit;
					else
						event_type = Select_and_execution();

					global.step_time = dt;
					if(cal_temperature) Calculate_temperature();

					//export data
					export_t += dt;
					if (export_t >= export_step) {
						std::cout << std::endl << t << "\t" << global.volt * (global.stage >= 3 ? -1. : 1.) << "\t" << _cur
							<< "\t" << global.If_through << " " << event_type << " " << global.filament_length;
						export_t = 0;
					}
					if (output_pos) Export_pos(name_pos);
					if (output_iv) Export_iv(t, global.volt * (global.stage >= 3 ? -1. : 1.), _cur, name_iv);

					//time advance
					t += dt;
					cycletime += dt * (i % 2 ? -1. : 1.);
					global.volt = cycletime * para.sweep_rate;
				}
			}
		}
	}
	else if (mode == 2)
	{
		global.stage = 3;
		global.volt = std::get<1>(stage[2]);
		for (; cycle > 0; --cycle)
		{
			//Reverse_id();
			double export_t = 0;
			t = -setting_time * 0.2;
			while (t <= setting_time*1.5)
			{
				//kMC part
				global.volt = std::get<1>(stage[2])*RLC_modification(para.RLC_R, para.RLC_L, para.RLC_C, t, setting_time);
				Init();
				double _cur = Calculate_Current();
				double dt = Time_advancing();
				double event_type = 0;
				if (dt > para.time_limit * setting_time || std::isnan(dt))
					dt = para.time_limit * setting_time;
				else
					event_type = Select_and_execution();

				//export data
				export_t += dt;
				if (export_t >= export_step* setting_time) {
					std::cout << std::endl << t << "\t" << global.volt << "\t" << _cur
						<< "\t" << global.If_through << " " << event_type << " " << global.filament_length;
					export_t = 0;					
				}
				if (output_pos) Export_pos(name_pos);
				if (output_iv) Export_iv(t, global.volt, _cur, name_iv);

				//time advance
				t += dt;
			}
		}
	}
	else
	{
		std::cout << "mode error";
	}
	if (write)
	{
		Export_POT("final");
	}
}