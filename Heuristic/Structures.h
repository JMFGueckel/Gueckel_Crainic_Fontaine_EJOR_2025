#pragma once

#include <iostream>
#include <vector>
#include <map>



//Structures

struct Solution
{
	double first_tier_costs = 0;
	double second_tier_costs = 0;
	double total_costs = 0;
	bool feasibility = false;
	bool first_tier_feasibility = false;
	bool second_tier_feasibility = false;
	bool connection_feasibility = false;
	int computation_time = 0;

	// Add the decision variables
	//First-tier decision variables
	std::vector<bool> y_r;
	std::vector<std::vector<std::vector<bool>>> x_d_z_r;


	// Release Dates
	std::vector<int> release_dates;


	// Second-tier decision variables
	std::vector <std::vector<std::vector<int>>> routes_per_satellite;
	std::vector<std::vector<int>> start_time_sat_route;
	std::vector <std::vector<std::vector<int>>> arrival_time_sat_route_id;
	std::vector<std::vector<int>> lsp_per_sat_route;

	std::vector<std::vector<int>> demand_sat_route_position; // Stores for each demand the satellite_id and the position

	std::vector<int> residual_per_service;


	// Residuals
	std::vector<std::vector<int>> a_z_p_residual;
	std::vector<std::vector<int>> b_z_p_residual;
	std::vector<std::vector<std::vector<int>>> a_z_p_m_residual;


	// alphas
	double alpha1;
	double alpha2;
};


struct Instance
{

	// Parameters that need to be calculated
	std::vector<int> lsp_per_demand;
	
	// Add the String_to_int map
	std::map<std::string, int>D_string_map;
	std::map<std::string, int>Z_string_map;
	std::map<std::string, int>T_string_map;
	std::map<std::string, int>M_string_map;
	std::map<std::string, int>E_string_map;


	// Add the Int_to_String map
	std::map<int, std::string>D_int_map;
	std::map<int, std::string>Z_int_map;
	std::map<int, std::string>T_int_map;
	std::map<int, std::string>M_int_map;
	std::map<int, std::string>E_int_map;


	// Add the sets
	std::vector<int> D;
	std::vector<int> Z;
	std::vector<int> T;
	std::vector<int> M;
	std::vector<int> R;
	std::vector<int> E;
	std::vector<int> K;
	std::vector<int> N;
	std::vector<int> P;


	// Add subsets with one key
	std::vector<std::vector<int>> D_n;
	std::vector<std::vector<int>> K_n;
	std::vector<std::vector<int>> K_z;
	std::vector<std::vector<int>> R_n;
	std::vector<std::vector<int>> T_m;
	std::vector<std::vector<int>> Z_r;
	

	// Add Subsets with two keys
	std::vector<std::vector<std::vector<int>>> R_d_z;
	std::vector<std::vector<std::vector<int>>> R_p_z;


	// Add Subsets with three keys
	std::vector < std::vector < std::vector < std::vector<int>>>> R_p_e_t;
	std::vector < std::vector < std::vector < std::vector<int>>>> R_p_z_m;


	// Add second-tier servicetime
	int servicetime; 
	int servicetime_second;
	int time_between_first_and_second_tier;

	// Add parameters with one key
	std::vector<int> b_d;
	std::vector<int> ba_d;
	std::vector<int> e_r;
	std::vector<double> k_r;
	std::vector<int> t_r;
	std::vector<int> u_t;
	std::vector<int> v_d;
	std::vector<int> z_k_start;
	std::vector<int> z_k_end;
	std::vector<int> start_r;
	std::vector<int> end_r;
	std::vector<int> m_r;

	// Add parameters with two keys
    std::vector<std::vector<int>> a_z_p;
	std::vector<std::vector<int>> b_z_p;
	std::vector<std::vector<double>> CDist_i_j;
	std::vector<std::vector<double>> SDist_i_j;
	std::vector<std::vector<double>> f_d_e;
	std::vector<std::vector<int>> n_e_t;
	std::vector<std::vector<double>> c_z_d;
	std::vector<std::vector<double>> c_i_j;
	std::vector<std::vector<int>> Pi_r_z;
	std::vector<std::vector<double>> p_z_d;
	std::vector<std::vector<double>> p_i_j;


	// Add parameter with three keys
	std::vector<std::vector<std::vector<int>>> a_z_p_m;

	// second-tier capacity
	int second_tier_capacity;

};



void read_json_instance(const std::string& file_path, Instance& instance);
void print_instance_information(Instance& instance);


// Pre calculations
void determine_lsp_per_demand(Instance& my_instance);


// First-tier construction heuristic
void initialize_empty_solution(Instance my_instance, Solution& my_solution);
void greedy_construction_heuristic(Instance my_instance, Solution& my_solution, int K, double alpha);
std::vector<int> ils_perturbation(Instance my_instance, Solution& my_solution, std::vector<int>& active_services, std::vector<std::vector<int>>& sat_service_per_demand, std::vector<double>&  lsp_residual_allowed_demand_volume, std::vector<int> lsp_per_service, std::vector<int> lsp_per_demand);
std::vector<int> ils_integrated_perturbation(Instance my_instance, Solution& my_solution, std::vector<int>& active_services, std::vector<std::vector<int>>& sat_service_per_demand, std::vector<double>& lsp_residual_allowed_demand_volume, std::vector<double>& lsp_residual_allowed_demand_volume_second, std::vector<int> lsp_per_service, double removal_operator_random_probability, double insertion_operator_random_probability);

// Release dates
void determine_releas_dates(Instance my_instance, Solution& my_solution);

// Local search 
void integrated_cycle_based_local_search(Instance my_instance, Solution& my_solution, int iterations, double alpha, double alpha_second, int perturbations, int tabu_list_length, int max_number_deleted_demands, double removal_operator_random_probability, double insertion_operator_random_probability, int time_limit_in_seconds, int number_perturbations_with_no_improvement,  double first_tier_service_threshold, double ls_linear_threshold);

// Second-tier construction heuristic
void initialize_second_tier_empty_solution(Instance my_instance, Solution& my_solution);
void second_tier_construction_heuristic(Instance my_instance, Solution& my_solution,  double alpha, int capacity);
void best_insertion_heuristic(Instance my_instance, Solution& my_solution, int capacity, int iterations, double alpha);
double delete_second_tier_demand(Instance my_instance, Solution& my_solution, int demand, int satellite);
void insert_second_tier_demand(Instance my_instance, Solution& my_solution, int demand, int satellite, int route_id, int position);

std::vector<double> determine_insertion_costs(Instance my_instance, Solution my_solution, int demand, int satellite, int release_date, std::vector<double> lsp_residual_allowed_demand_volume);

// Evaluate costs
double evaluat_first_tier_costs(Solution& my_solution, Instance& my_instance, bool second_tier_routing_approximation);
double evaluat_second_tier_costs(Solution my_solution, Instance my_instance);
double evaluat_service_operating_cost(Solution my_solution, Instance my_instance);

// evaluate feasibility
bool check_first_tier_feasibility(Instance my_instance, Solution my_solution, double alpha);
bool check_second_tier_feasibility(Instance my_instance, Solution my_solution, double alpha);
bool check_connection_feasibility(Instance my_instance, Solution my_solution);

// First-tier cycle-based ils
void cycle_based_local_search(Instance my_instance, Solution& my_solution, int iterations, double alpha, int perturbations);

// Write solution to .txt file
void write_solution_file(std::string instance_name, std::string file_path, Solution S, Instance my_instance, int time_limit, int perturbation_without_improvement, int perturbation, int tabu_list_length, int max_nu_deleted_demands, double rand_removal_prob, double rand_insertion_prob, int max_ls_iterations,  double first_tier_service_threshold, double linear_ls_threshold);