#pragma once
#include<tuple>

class RUN
{
public:
	void get_settings();
	void run();
private:
	void create_output_file();
	double t = 0;
	int output_pos = 1;
	std::string name_pos;
	int output_iv = 1;
	std::string name_iv;
	std::tuple<int, double> stage[4];
	int cycle = 1;
	int mode = 1;
	double setting_time = 100e-9;
	double export_step = 1e-3;
	int read = 0;
	int write = 0;
	int cal_temperature = 0;

	double init_V = 0;
};