#pragma once
#include<vector>
#include"parameter.h"

struct POT
{
	double potential = 0;
	int status_Vo = 0;			//0 no O vacancy|1 have O vacancy|-1 have cathode O vacancy
	double field_strength[3] = { 0 };		//Electric field strength
	double field_strength_s = 0;
	int x = 0;
	int y = 0;
	int z = 0;
	int layer_id = -1;			//-1: legacy/no-layers mode, use flat para.* fields
	double neighbor_num[cons.max_neighbor_distance*cons.max_neighbor_distance + 1];
	double T = para.T;
};

struct EVENT
{
	int event_type = 0;
	int id[2][3];
	double rate = 0;
};

void Global_init();
void Reverse_id();
int If_Near_Edge(int, int, int);
void Add_Vo(int, int, int);
int Search_edge();
void Get_edge_site(std::vector<std::vector<int>>&);
void Diffusion();
bool In_Box(int, int, int);
void Init();
int Select_and_execution();
double Time_advancing();