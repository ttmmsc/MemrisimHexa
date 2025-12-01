#pragma once
#include"model.h"
#include"event.h"

double Calculate_distance(POT&, POT&);
int Calculate_distance2(POT&, POT&);
void Calculate_elecfield();
void Calculate_temperature();
double Calculate_Rate(EVENT&);
double Calculate_Schottky_Emission(double);
double Calculate_Poole_Frenkel_Emission(double);
double Calculate_Elec_Tunelling(double, double, double);
double Calculate_Current();
double RLC_modification(double, double, double,double,double);