#pragma once
#include"setting.h"

struct GLOBAL
{
	int If_through = 0;
	int stage = 0;
	double volt = 0;
	double current = 0;
	double filament_length = 0;
	double rate_sum = 0;
	int reaction_type = 0;
	double V_a = 0, V_b = volt;
	int Export_time = 1;
	int Vo_number = 0;
	double step_time = 1e-10;
	double V_effective = 0;
	std::vector<std::vector<double>> J_line;
	std::vector<std::vector<double>> gap_length;
	std::vector<std::vector<double>> resistance_length;
	std::vector<std::vector<int>> surface;
	std::vector<std::vector<std::vector<POT>>> pot;
	std::vector<EVENT> event;
};
extern GLOBAL global;