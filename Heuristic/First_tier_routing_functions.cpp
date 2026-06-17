#include <iostream>
#include <fstream>
#include <nlohmann/json.hpp>
#include <vector>
#include <cstdlib>
#include <ctime>
#include <dirent.h>
#include "Structures.h"
#include <chrono>


// Sonntag To do:
// Cooperation in Perturbation berücksichtigen
// - Rerouting of current demand under consideration of cooperation intensity
// - After that, if residual of the specific lsp is smaller than cumulated demand, open a service from this lsp,  otherwise open a random service



// Was muss hier noch geschehen?
// 1. Make candidate services for each lsp
// If lsp restriction is violated, open a service from this lsp

// Local search: Hier muss ich nur für die demands die beschränkungen berücksichtigen

// ILS Perturbation:
// Hier eventuell öffnen von Service in abhängigkeit des vorher geschlossenen oder der demands
// Alpha als parameter rein



void initialize_empty_solution(Instance my_instance,  Solution& my_solution) {
	
	//std::cout << "Length of services " << my_instance.R.size() << std::endl;

	my_solution.y_r.resize(my_instance.R.size(), false);
	//std::cout << "y_r[0]= " << my_solution.y_r[0] << std::endl;

	my_solution.x_d_z_r.resize(my_instance.D.size());

	for (auto& demand : my_instance.D) {
		my_solution.x_d_z_r[demand].resize(my_instance.Z.size());

		for (auto& satellite : my_instance.Z) {
			my_solution.x_d_z_r[demand][satellite].resize(my_instance.R.size());
		}

	}
	// Initialize with zeros (false)
	for (auto& service : my_instance.R) {
		my_solution.y_r[service] = false;
	}

	for (auto& demand : my_instance.D) {
		for (auto& satellite : my_instance.Z) {
			for (auto& service : my_instance.R) {
				my_solution.x_d_z_r[demand][satellite][service] = false;
			}
		}
	}
}




// To do morgen:
// ensure satellite feasibility and check via the feasibility functions
// Let it run 100 times and look how often improvements occur
// Programm the ils_perturbation function: Randomly clode satellite and reasssign the demand. Eventuell als extra funktion oder innerhalb. Nachschauen! Auch sicherstellen, dass es immer feasible bleibt, im Zweifel anderen Service öffnen
// Include perturbation and check improvement in % 



void greedy_construction_heuristic(Instance my_instance, Solution& my_solution, int K, double alpha) {

	// Initialize empty solution vector
	std::vector<Solution> solution_vector;
	std::vector<double> solution_value;
	std::cout << "First-tier greedy construction heuristic starts" << std::endl;
	

	int iterator  = 1;
	srand(time(NULL));

	// Determine for each LSP the demand volume that can be assigned to others
	std::vector<double>  lsp_allowed_demand_volume(my_instance.N.size());

	std::vector<double>  lsp_residual_allowed_demand_volume(my_instance.N.size());

	for (auto& lsp : my_instance.N) {
		int total_demand_volume = 0;
		for (auto& demand : my_instance.D_n[lsp]) {
			total_demand_volume = total_demand_volume + my_instance.v_d[demand];
		}
		lsp_allowed_demand_volume[lsp] = (1 - alpha) * total_demand_volume;
		lsp_residual_allowed_demand_volume[lsp] = (1 - alpha) * total_demand_volume;

		//std::cout << "Allowed demand volume for other lsps at lsp:" << lsp << " is " << (1 - alpha) * total_demand_volume << std::endl;
	}

	// Determine for each demand to which LSP it belongs
	std::vector<int> lsp_per_demand(my_instance.D.size());

	for (auto& demand : my_instance.D) {
		for (auto& lsp : my_instance.N) {
			if (std::find(my_instance.D_n[lsp].begin(), my_instance.D_n[lsp].end(), demand) != my_instance.D_n[lsp].end()) {
				lsp_per_demand[demand] = lsp;
			}
		}

		//std::cout << "Demand " << demand << " LSP" << lsp_per_demand[demand] << std::endl;

	}

	// Determine for each service to which lsp it belongs
	std::vector<int> lsp_per_service(my_instance.R.size());

	for (auto& service : my_instance.R) {
		for (auto& lsp : my_instance.N) {
			if (std::find(my_instance.R_n[lsp].begin(), my_instance.R_n[lsp].end(), service) != my_instance.R_n[lsp].end()) {
				lsp_per_service[service] = lsp;
			}
		}

		//std::cout << "Service " << service << " LSP" << lsp_per_service[service] << std::endl;

	}
	


	outer:
	while (iterator < K) {

		initialize_empty_solution(my_instance, my_solution);
		
		lsp_residual_allowed_demand_volume = lsp_allowed_demand_volume;

		// Initialize served demands
		std::vector<int> served_demands;

		while (served_demands.size() < my_instance.D.size()) {

			// Determine all Services that can be performed and insert them in the candidate_service vector
			std::vector<int> candidate_service;
			for (auto& service : my_instance.R) {
				// check if service r is not used already
				if (my_solution.y_r[service] == true) {
					//std::cout << "Service " << service << " is already selected, therefore continue with next servcie" << std::endl;
					continue;
				}

				//std::cout << "Service " << service << std::endl;

				// Set feasibility to true
				bool fleet_size_feasibility = true;

				// Check fleet size
				int cdc = my_instance.e_r[service];

				int vehicle_type = my_instance.t_r[service];

				// Loop over all periods 
				for (int period = my_instance.start_r[service]; period <= my_instance.end_r[service]; period++) {

					//std::cout << " Period " << period << std::endl;
					//std::cout << " CDC " << cdc << std::endl;
					//std::cout << " vehicle type " << vehicle_type << std::endl;

					double sum = 0;

					// Wichtig: Das noch schöner über Instanzengenerierung regeln
					if (period >= my_instance.P.size()) {
						continue;
					}
					//std::cout << "period" << period << std::endl;
					//std::cout << "cdc" << cdc << std::endl;
					//std::cout << "vehicle_type" << vehicle_type << std::endl;

					//std::cout << "Size of subset " << my_instance.R_p_e_t[period][cdc][vehicle_type].size() << std::endl;

					for (auto& services_subset : my_instance.R_p_e_t[period][cdc][vehicle_type]) {

						if (my_solution.y_r[services_subset] == true && my_instance.t_r[services_subset] == vehicle_type) {
							sum = sum + 1;
						}
					}

					if (sum > my_instance.n_e_t[cdc][vehicle_type] - 1) {
						//std::cout << "Here we are infeasible fleetsize" << sum << std::endl;
						fleet_size_feasibility = false;

					}
				}

				// Check satellite capacity constraints
				bool satellite_feasibility = true;
				for (auto& satellite : my_instance.Z_r[service]) {

					// Hier dann später nur über Perioden iterieren in der der jeweilige Service unterwegs ist
					for (auto& period : my_instance.P) {

						double sum = 0;
						for (auto& service : my_instance.R_p_z[period][satellite]) {
							sum = sum + my_solution.y_r[service];
						}

						if (sum + 1 > my_instance.a_z_p[satellite][period]) {
							satellite_feasibility = false;
							//std::cout << "capacity=" << my_instance.a_z_p[satellite][period] << std::endl;
							//std::cout << "Here we are infeasible satellite " << sum << " Service not allowed: " << service << std::endl;
						}
						for (auto& mode : my_instance.M) {
							double inner_sum = 0;
							for (auto& innerservice : my_instance.R_p_z_m[period][satellite][mode]) {
								inner_sum = inner_sum + my_solution.y_r[innerservice];
							}


							if (inner_sum + 1 > my_instance.a_z_p_m[satellite][period][mode]) {
								satellite_feasibility = false;
								//std::cout << "Here we are infeasible satellite inner" << inner_sum << " Service not allowed: " << service << std::endl;
							}
						}

					}
				}

				if (satellite_feasibility == true && fleet_size_feasibility == true) {
					candidate_service.push_back(service);
				}
			}

			if (candidate_service.size() == 0) {

				iterator = iterator + 1;
				solution_vector.push_back(my_solution);
				//std::cout << "Iterator: " << iterator << std::endl;
				solution_value.push_back(99999999);
				goto outer;
			}

			// Randomly open a service out of the candidate list
			//std::cout << "size: " << candidate_service.size() << std::endl;
			int random_index = rand() % candidate_service.size(); // generate random index
			int selected_service = candidate_service[random_index]; // accesrandom_index]s element at random index
			//std::cout << "Service " << selected_service << " from lsp " << lsp_per_service[selected_service] << " is selected " << std::endl;


			// change decision variable value
			my_solution.y_r[selected_service] = true;
			//std::cout << "Selected service " << selected_service << "is now active " << my_solution.y_r[selected_service] << std::endl;


			// Initialize service capacity
			int rest_capacity = my_instance.u_t[my_instance.t_r[selected_service]];
			//std::cout << "Rest capacity: " << rest_capacity << std::endl;

			// For each demand assign if possible (under consideration of capacity constraints

			for (auto& demand : my_instance.D) {

				

				// Check if demand is already served
				if (std::find(served_demands.begin(), served_demands.end(), demand) != served_demands.end()) {
					//std::cout << "Demand " << demand << " is already served " << std::endl;
					continue;
				}

				// Cooperation intentisty constraint 
				if (lsp_per_demand[demand] != lsp_per_service[selected_service] && lsp_residual_allowed_demand_volume[lsp_per_demand[demand]] - my_instance.v_d[demand] < 0) {
					continue;
				}



				// Check if starting time of service is after release date
				if (my_instance.start_r[selected_service] < my_instance.ba_d[demand]) {
					continue;
				}
				

				// Check if rest capacity is enough
				if (rest_capacity - my_instance.v_d[demand] >= 0) {
					//std::cout << "Rest_capacity is enough" << std::endl;

				}
				else {
					//std::cout << "Continue with next demand" << std::endl;
					continue;
				}

				//std::cout << "Check satellite/time restriction " << rest_capacity << std::endl;
				// Hier könnte man auch nur über die loopen die angefahren werden von dem Service - spart Rechenzeit
				std::vector<int> allowed_satellites;

				
				for (auto& satellite : my_instance.Z) {

					if (my_instance.Pi_r_z[selected_service][satellite] >= my_instance.b_d[demand] - my_instance.p_z_d[satellite][demand]) {
						//std::cout << "Time violation of service " << selected_service << " at satellite " << satellite << " for demand " << my_instance.D_int_map[demand] << std::endl;
						continue;
					}

					std::vector<int> periods;
					for (int i = my_instance.Pi_r_z[selected_service][satellite]; i <= my_instance.Pi_r_z[selected_service][satellite] + my_instance.servicetime; i++) {
						periods.push_back(i);
					}

					bool satellite_freight_feasibility = true;
					for (auto& period : periods) {
						int sum = 0;
						for (auto& inner_demand : my_instance.D) {
							for (auto& inner_service : my_instance.R_p_z[period][satellite]) {
								sum = sum + my_solution.x_d_z_r[inner_demand][satellite][inner_service] * my_instance.v_d[inner_demand];
							}
						}

						if (sum + my_instance.v_d[demand] > my_instance.b_z_p[satellite][period]) {
							satellite_freight_feasibility= false;
						}
					}

					if (satellite_freight_feasibility == true) {
						//std::cout << "Satellite has enough capacity" << std::endl;
						allowed_satellites.push_back(satellite);
					}
	
				}

					

			
				if (allowed_satellites.size() == 0) {
					continue;
				}

				//std::cout << "Allowed Satellites for Service " << selected_service << " and demand " << my_instance.D_int_map[demand] << std::endl;
				//for (auto& sat : allowed_satellites) {
					//std::cout << sat << std::endl;
				//}

				// Assign demand to the "cheapest" satellite in terms of distance
				int cheapest_satellite;
				float cheapest_costs = 9999999999;
				for (auto& sat : allowed_satellites) {
					if (my_instance.c_z_d[sat][demand] < cheapest_costs) {
						cheapest_satellite = sat;
					}
				}

				//std::cout << "The cheapest satellite for demand " << my_instance.D_int_map[demand] << " is " << my_instance.Z_int_map[cheapest_satellite] << " Service " << selected_service << std::endl;
				//std::cout << "Demand " << my_instance.D_int_map[demand] << "gets assigned" << std::endl;
				// Insert the demand at "cheapest" satellite
				my_solution.x_d_z_r[demand][cheapest_satellite][selected_service] = true;

				// Update residual capacity
				if (lsp_per_demand[demand] != lsp_per_service[selected_service]) {
					lsp_residual_allowed_demand_volume[lsp_per_demand[demand]] = lsp_residual_allowed_demand_volume[lsp_per_demand[demand]] - my_instance.v_d[demand];
					//std::cout << "For LSP " << lsp_per_demand[demand] << " reduction by " << my_instance.v_d[demand] << std::endl;
				}
				
				served_demands.push_back(demand);

				rest_capacity = rest_capacity - my_instance.v_d[demand];
				//std::cout << "Rest capacity: " << rest_capacity << std::endl;
			}

		

			//std::cout << "Served demands vector" << std::endl;
			//for (auto& element : served_demands) {
				//std::cout << element << std::endl;
			//}
		}

		iterator = iterator + 1;
		solution_vector.push_back(my_solution);
		//std::cout << "Iterator: " << iterator << std::endl;
		solution_value.push_back(evaluat_first_tier_costs(my_solution, my_instance, true));
		

	}
	
	for (auto& solution_value : solution_value) {
		//std::cout << " Value is " << solution_value << std::endl;
	}

	std::cout << "Construction heuristic finished" << std::endl;


	// assign my_solution to the solution with minimum costs
	auto min_it = std::min_element(solution_value.begin(), solution_value.end());
	int min_index = std::distance(solution_value.begin(), min_it);
	std::cout << "The minimum value is " << *min_it << " at index " << min_index << " with K= " << K << " Iterations" << std::endl;

	// Assign the minimum cost solution to my_solution
	my_solution = solution_vector[min_index];

	// print out the solution
	//std::cout << "Solution values:" << std::endl;
	//for (auto& solution : solution_value) {
	//	std::cout << solution << " " << std::endl;
	//}

	// Adjust residual_allowed_demand_volume
	for (auto& lsp : my_instance.N) {
		lsp_residual_allowed_demand_volume[lsp] = lsp_allowed_demand_volume[lsp];
		for (auto& demand : my_instance.D_n[lsp]) {
			// if demand is assigned to another service, then reduce the residual_allowed_demand_volume
			for (auto& service : my_instance.R) {
				for (auto& satellite : my_instance.Z) {
					if (my_solution.x_d_z_r[demand][satellite][service] == 1) {
						if (lsp_per_service[service] != lsp) {
							lsp_residual_allowed_demand_volume[lsp] = lsp_residual_allowed_demand_volume[lsp] - my_instance.v_d[demand];
						}
					}
				}
			}

		}
	}

	//std::cout << "Print residual demand volume" << std::endl;
	for (auto& lsp : my_instance.N) {
		//std::cout << "LSP: " << lsp << " Residual: " << lsp_residual_allowed_demand_volume[lsp] << std::endl;
	}

}
	
	
	




void integrated_cycle_based_local_search(Instance my_instance, Solution& my_solution, int iterations, double alpha, double alpha_second, int perturbations, int tabu_list_length, int max_number_deleted_demands, double removal_operator_random_probability, double insertion_operator_random_probability, int time_limit_in_seconds, int number_perturbations_with_no_improvement, double first_tier_service_threshold, double ls_linear_threshold) {


	auto startTime = std::chrono::steady_clock::now();

	// Initialize best solution with current solution
	Solution best_solution = my_solution;
	double best_solution_value = evaluat_first_tier_costs(my_solution, my_instance, false) + evaluat_second_tier_costs(my_solution, my_instance);

	std::cout << "ILS starts " << std::endl;
	std::cout << "Start solution value is: " << best_solution_value << std::endl;


	
	// Determine for each LSP the demand volume that can be assigned to others
	std::vector<double>  lsp_allowed_demand_volume(my_instance.N.size());

	std::vector<double>  lsp_residual_allowed_demand_volume(my_instance.N.size());

	// Allowed demand volume is total demand volume  * (1-alpha)
	for (auto& lsp : my_instance.N) {
		int total_demand_volume = 0;
		for (auto& demand : my_instance.D_n[lsp]) {
			total_demand_volume = total_demand_volume + my_instance.v_d[demand];
		}
		lsp_allowed_demand_volume[lsp] = (1 - alpha) * total_demand_volume;
		lsp_residual_allowed_demand_volume[lsp] = (1 - alpha) * total_demand_volume;
		//std::cout << "Allowed demand volume for other lsps at lsp:" << lsp << " is " << (1 - alpha) * total_demand_volume << std::endl;
	}

	// Determine for each service to which lsp it belongs
	std::vector<int> lsp_per_service(my_instance.R.size());

	for (auto& service : my_instance.R) {
		for (auto& lsp : my_instance.N) {
			if (std::find(my_instance.R_n[lsp].begin(), my_instance.R_n[lsp].end(), service) != my_instance.R_n[lsp].end()) {
				lsp_per_service[service] = lsp;
			}
		}
	}

	// Adjust residual_allowed_demand_volume by subtracting all demands that are assigned to another lsp
	for (auto& lsp : my_instance.N) {
		for (auto& demand : my_instance.D_n[lsp]) {
			// if demand is assigned to another service, then reduce the residual_allowed_demand_volume
			for (auto& service : my_instance.R) {
				for (auto& satellite : my_instance.Z) {
					if (my_solution.x_d_z_r[demand][satellite][service] == 1) {
						if (lsp_per_service[service] != lsp) {
							lsp_residual_allowed_demand_volume[lsp] = lsp_residual_allowed_demand_volume[lsp] - my_instance.v_d[demand];
						}
					}
				}
			}

		}
	}


	// Determine residual per service: Capacity minus already assigned demand volume
	my_solution.residual_per_service.resize(my_instance.R.size());
	for (auto& service : my_instance.R) {
		my_solution.residual_per_service[service] = my_instance.u_t[my_instance.t_r[service]];
		//std::cout << "Service " << service << " has capacity:" << my_solution.residual_per_service[service] << std::endl;

	}
	for (auto& service : my_instance.R) {
		for (auto& demand : my_instance.D) {

			for (auto& satellite : my_instance.Z) {
			if (my_solution.x_d_z_r[demand][satellite][service] == 1) {
				my_solution.residual_per_service[service] = my_solution.residual_per_service[service] - my_instance.v_d[demand];
				}

			}

		}
	}


	// Second-tier residual demand volume
	std::vector<double>  lsp_allowed_demand_volume_second(my_instance.N.size());

	std::vector<double>  lsp_residual_allowed_demand_volume_second(my_instance.N.size());
	for (auto& lsp : my_instance.N) {
		int total_demand_volume = 0;
		for (auto& demand : my_instance.D_n[lsp]) {
			total_demand_volume = total_demand_volume + my_instance.v_d[demand];
		}
		lsp_allowed_demand_volume_second[lsp] = (1 - alpha_second) * total_demand_volume;
		lsp_residual_allowed_demand_volume_second[lsp] = (1 - alpha_second) * total_demand_volume;
		//std::cout << "Allowed demand volume for other lsps at lsp:" << lsp << " is " << (1 - alpha) * total_demand_volume << std::endl;
	}

	// Determine the residual_allowed  demand volume for each lsp by subtracting all demands that are assigned to another lsp
	for (auto& lsp : my_instance.N) {
		for (auto& demand : my_instance.D_n[lsp]) {
			for (auto& satellite : my_instance.Z) {
				for (int route_id = 0; route_id < my_solution.routes_per_satellite[satellite].size(); route_id++) {
					for (int demand_id = 0; demand_id < my_solution.routes_per_satellite[satellite][route_id].size(); demand_id++) {
						if (my_solution.routes_per_satellite[satellite][route_id][demand_id] == demand && my_solution.lsp_per_sat_route[satellite][route_id] != lsp) {
							lsp_residual_allowed_demand_volume_second[lsp] = lsp_residual_allowed_demand_volume_second[lsp] - my_instance.v_d[demand];
						}
					}
				}
			}
		}
	}


	// Calculate satellite capacity esiduals for services at satellite z in period p 
	my_solution.a_z_p_residual.resize(my_instance.Z.size());
	for (auto& satellite : my_instance.Z) {
		my_solution.a_z_p_residual[satellite].resize(my_instance.P.size());
		for (auto& period : my_instance.P) {
			// Sum up the amount of satellites that operate in period p at sattelite z
			int sum = 0;
			for (auto& service : my_instance.R_p_z[period][satellite]) {
				if (my_solution.y_r[service] == 1) {
	
					sum = sum + 1;

				}
			}
			my_solution.a_z_p_residual[satellite][period] = my_instance.a_z_p[satellite][period] - sum;
		}
	}
	for (auto& satellite : my_instance.Z) {

		for (auto& period : my_instance.P) {

			//std::cout << " Residual for satellite " << satellite << " and period " << period << " is " << my_solution.a_z_p_residual[satellite][period] << std::endl;
		}
	}

	// Now the same but also per mode
	my_solution.a_z_p_m_residual.resize(my_instance.Z.size());
	for (auto& satellite : my_instance.Z) {
		my_solution.a_z_p_m_residual[satellite].resize(my_instance.P.size());

		for (auto& period : my_instance.P) {
			my_solution.a_z_p_m_residual[satellite][period].resize(my_instance.M.size());

			for (auto& mode : my_instance.M) {


				// Sum up the amount of satellites that operate in period p at sattelite z
				int sum = 0;
				for (auto& service : my_instance.R_p_z_m[period][satellite][mode]) {
					if (my_solution.y_r[service] == 1) {
						sum = sum + 1;

					}

				}
				my_solution.a_z_p_m_residual[satellite][period][mode] = my_instance.a_z_p_m[satellite][period][mode] - sum;

			}
		}
	}


	// Calculate demand residual per satellite and period
	my_solution.b_z_p_residual.resize(my_instance.Z.size());
	for (auto& satellite : my_instance.Z) {
		my_solution.b_z_p_residual[satellite].resize(my_instance.P.size());

		for (auto& period : my_instance.P) {

			// Sum up the amount of satellites that operate in period p at sattelite z
			int sum = 0;
			for (auto& service : my_instance.R_p_z[period][satellite]) {
				for (auto& demand : my_instance.D) {	
					if (my_solution.x_d_z_r[demand][satellite][service] == 1) {
						sum = sum + my_instance.v_d[demand];
					}
				}

			}

			my_solution.b_z_p_residual[satellite][period] = my_instance.b_z_p[satellite][period] - sum;
		}
	}



	// Determine active_services, afterwards adapt dynamically
	std::vector<int> active_services;
	for (auto& service : my_instance.R) {
		if (my_solution.y_r[service] == 1) {
			//std::cout << "Service:" << service << " is active" << std::endl;
			active_services.push_back(service);
		}
	}

	// Determine sat_service_per_demand, afterwards adapt dynamically
	std::vector<std::vector<int>> sat_service_per_demand;
	for (auto& demand : my_instance.D) {
		for (auto& satellite : my_instance.Z) {
			for (auto& service : my_instance.R) {
				if (my_solution.x_d_z_r[demand][satellite][service] == 1) {
					//std::cout << "Demand " << demand << " is assigned to satellite " << satellite << " and service " << service << std::endl;
					std::vector<int> sat_service = { satellite, service };
					sat_service_per_demand.push_back(sat_service);
				}
			}
		}
	}


	double service_op_cost = evaluat_service_operating_cost(my_solution, my_instance);

	double best_service_op_cost = service_op_cost;


	// Initialize perturbation iterator
	int perturbation_iterator = 0;

	int perturbation_with_no_improvement_counter = 0;

	while (perturbation_with_no_improvement_counter <= number_perturbations_with_no_improvement) {


		// other condition is the time limit
		auto currentTime = std::chrono::steady_clock::now();
		auto elapsedSeconds = std::chrono::duration_cast<std::chrono::seconds>(currentTime - startTime).count();
		if (elapsedSeconds >= time_limit_in_seconds) {
			break; // Time limit reached, exit the loop
		}

		//std::cout << "Perturbation iterator: " << perturbation_iterator << std::endl;

		// Initialize local search iterator
		int iterator = 0;

		// Tabu List
		std::vector<int> tabu_list(tabu_list_length,9999);

		double current_solution_value_ls = evaluat_first_tier_costs(my_solution, my_instance, false) + evaluat_second_tier_costs(my_solution, my_instance);

		//double current_solution_value_ls_dynamically = evaluat_first_tier_costs(my_solution, my_instance, false) + evaluat_second_tier_costs(my_solution, my_instance);

		double current_solution_value_ls_dynamically = current_solution_value_ls;

		
		// Local Search iterator
		while (iterator < iterations) {

			// save current solution
			auto current_solution_value_ls_saved = current_solution_value_ls_dynamically;

			Solution current_solution = my_solution;
			auto sat_service_per_demand_saved = sat_service_per_demand;

			// determine valid elements -> all elements that are not included in the tabu list
			std::vector<int> valid_elements;
			for (const auto& element : my_instance.D) {
				if (std::find(tabu_list.begin(), tabu_list.end(), element) == tabu_list.end()) {
					valid_elements.push_back(element);
				}
			}

			// Determine the number of demands that should be drawn out
			int num_elements_to_draw = std::rand() % max_number_deleted_demands + 1 ; // Add one so that the numbers start at 1 and end at max_number_deleted_demands


			// select randomly the demands
			std::vector<int> random_elements;
			for (int i = 0; i < num_elements_to_draw; ++i) {
				int random_index = std::rand() % valid_elements.size();
				int random_element = valid_elements[random_index];

				// Remove the drawn element from the vector
				valid_elements.erase(valid_elements.begin() + random_index);

				random_elements.push_back(random_element);
			}


			// Delete demands from current solution
			for (auto& random_demand : random_elements) {
			
				// Determine satellite and service
				int specific_satellite = sat_service_per_demand[random_demand][0];
				int specific_service = sat_service_per_demand[random_demand][1];

				// insert in tabu list
				tabu_list.insert(tabu_list.begin(), random_demand);
				tabu_list.pop_back();

				// Delete from first-tier solution
				my_solution.x_d_z_r[random_demand][specific_satellite][specific_service] = 0;
				
				// adjust solution value
				current_solution_value_ls_dynamically = current_solution_value_ls_dynamically - my_instance.f_d_e[random_demand][my_instance.e_r[specific_service]];


				// Adjust residual service capacity
				my_solution.residual_per_service[specific_service] = my_solution.residual_per_service[specific_service] + my_instance.v_d[random_demand];

				
				// Adjust residual satellite capacity
				for (int service_periods = my_instance.Pi_r_z[specific_service][specific_satellite];service_periods <= my_instance.Pi_r_z[specific_service][specific_satellite] + my_instance.servicetime; service_periods++) {
					my_solution.b_z_p_residual[specific_satellite][service_periods] = my_solution.b_z_p_residual[specific_satellite][service_periods] + my_instance.v_d[random_demand];
				}

				// Adjust cooperation residual on first and second-tier
				if (my_instance.lsp_per_demand[random_demand] != lsp_per_service[specific_service]) {
					lsp_residual_allowed_demand_volume[my_instance.lsp_per_demand[random_demand]] = lsp_residual_allowed_demand_volume[my_instance.lsp_per_demand[random_demand]] + my_instance.v_d[random_demand];
				}
				//std::cout << "Residual after deletion:" << lsp_residual_allowed_demand_volume[my_instance.lsp_per_demand[random_demand]] << std::endl;
				int sat = my_solution.demand_sat_route_position[random_demand][0];
				int specific_route_id = my_solution.demand_sat_route_position[random_demand][1];

				// if lsp is not the same, increase the residual
				if (my_solution.lsp_per_sat_route[sat][specific_route_id] != my_instance.lsp_per_demand[random_demand]) {
					lsp_residual_allowed_demand_volume_second[my_instance.lsp_per_demand[random_demand]] = lsp_residual_allowed_demand_volume_second[my_instance.lsp_per_demand[random_demand]] + my_instance.v_d[random_demand];
					//std::cout << " Demand " << random_demand << " belongs to " << my_instance.lsp_per_demand[random_demand] << " and is assigned to lsp " << my_solution.lsp_per_sat_route[sat][specific_route_id] << std::endl;
				}
				// Delete from second-tier solution and save cost
				double delete_cost_savings = delete_second_tier_demand(my_instance, my_solution, random_demand, sat_service_per_demand[random_demand][0]);

				// adjust the dynamically solution value
				current_solution_value_ls_dynamically = current_solution_value_ls_dynamically - delete_cost_savings;

			}


			// Insert each demand that was deleted
			for (auto& random_demand : random_elements) {


				// Initialize the cheapest_service and the insertion cost with 9999
				double insertion_costs = 9999;
				int cheapest_service = 9999;

				// Initialize a vector 
				std::vector<std::vector<int>> service_satellite_route_demand(my_instance.R.size(), std::vector<int>(3, 9999));


				for (auto& service : active_services) {


					// Check starting time feasibility
					if (my_instance.start_r[service] < my_instance.ba_d[random_demand]) {
						//std::cout << "Starting_Time infeasible " << service << std::endl;
						continue;
					}

					// Check service capacity 
					if (my_solution.residual_per_service[service] < my_instance.v_d[random_demand]) {
						//std::cout << "Demand " << random_demand << " Service " << service << " Capacity infeasible " << std::endl;
						continue;
					}

					// check cooperation intensity feasibility
					if (my_instance.lsp_per_demand[random_demand] != lsp_per_service[service] && lsp_residual_allowed_demand_volume[my_instance.lsp_per_demand[random_demand]] - my_instance.v_d[random_demand] < 0) {
						//std::cout << "Cooperation infeasible " << service << std::endl;
						continue;
					}					
					

					// Save the service insertion costs based on the assignment cost to the starting cdc
					double service_insertion_costs = my_instance.f_d_e[random_demand][my_instance.e_r[service]];


					// Initialize satellite_cost, cheapest satellite, cheapest_route and cheapest demand with values
					double satellite_cost = 9999;
					int cheapest_satellite = 9999;
					int cheapest_route = -1;
					int cheapest_demand_id = -1;

					// Now check for each satellite the feasibility and the cost
					for (auto& satellite : my_instance.Z_r[service]) {
						
						// Check time / distance feasibility
						if (my_instance.Pi_r_z[service][satellite] + my_instance.p_z_d[satellite][random_demand] > my_instance.b_d[random_demand]) {
							//std::cout << "Start time infeasible" << std::endl;
							continue;
						}

						// Check satellite demand feasibility constraint
						else {
							bool satellite_feasibility = true;
							//for (auto& period : my_instance.P) {
							//for(int period = my_instance.start_r[service]; period <= my_instance.end_r[service]; period++) {
							for (int period = my_instance.Pi_r_z[service][satellite]; period <= my_instance.Pi_r_z[service][satellite] + my_instance.servicetime; period++) {

								if (my_solution.b_z_p_residual[satellite][period] < my_instance.v_d[random_demand]) {
									satellite_feasibility = false;
									break;
								}
							}


							if (satellite_feasibility == false) {
								//std::cout << " Satellite " << satellite << " is infeasible" << std::endl;
								continue;
							}

							// If satellite is feasible, determine the insertion costs
							auto insertion_vector = determine_insertion_costs(my_instance, my_solution, random_demand, satellite, my_instance.Pi_r_z[service][satellite], lsp_residual_allowed_demand_volume_second);

							// If insertion costs are smaller than before, then update the cheapest_satellite
							if (insertion_vector[0] < satellite_cost) {
								cheapest_satellite = satellite;
								satellite_cost = insertion_vector[0];
								cheapest_route = insertion_vector[1];
								cheapest_demand_id = insertion_vector[2];
							}
						}
					}

					if (cheapest_satellite == 9999) {
						continue;
					}

					// Adjust the service insertion costs by adding the satellite insertion costs
					service_insertion_costs = service_insertion_costs + satellite_cost;


					// If the total insertion costs are smaller, then update
					if (service_insertion_costs < insertion_costs) {

						insertion_costs = service_insertion_costs;
						cheapest_service = service;
						service_satellite_route_demand[service][0] = cheapest_satellite;
						service_satellite_route_demand[service][1] = cheapest_route;
						service_satellite_route_demand[service][2] = cheapest_demand_id;
					}

				}

				// Break if no service is feasible
				if (cheapest_service == 9999) {
					my_solution = current_solution;
					sat_service_per_demand = sat_service_per_demand_saved;

					//current_solution_value_ls = current_solution_value_ls_saved;

					current_solution_value_ls_dynamically = current_solution_value_ls_saved;

					//std::cout << "Local Search interupted. Iterator" << iterator << " Perturbation iterator " << perturbation_iterator << std::endl;
					break;
				}

				current_solution_value_ls_dynamically = current_solution_value_ls_dynamically + insertion_costs;

				// Update solution
				my_solution.x_d_z_r[random_demand][service_satellite_route_demand[cheapest_service][0]][cheapest_service] = 1;

				// Adjust residual
				my_solution.residual_per_service[cheapest_service] = my_solution.residual_per_service[cheapest_service] - my_instance.v_d[random_demand];


				// Update satellite and service per demand
				sat_service_per_demand[random_demand][0] = service_satellite_route_demand[cheapest_service][0];
				sat_service_per_demand[random_demand][1] = cheapest_service;

				// Adjust residual satellite capacity
				for (int service_periods = my_instance.Pi_r_z[sat_service_per_demand[random_demand][1]][sat_service_per_demand[random_demand][0]];service_periods <= my_instance.Pi_r_z[sat_service_per_demand[random_demand][1]][sat_service_per_demand[random_demand][0]] + my_instance.servicetime; service_periods++) {
					my_solution.b_z_p_residual[sat_service_per_demand[random_demand][0]][service_periods] = my_solution.b_z_p_residual[sat_service_per_demand[random_demand][0]][service_periods] - my_instance.v_d[random_demand];
				}

				// Update release date
				my_solution.release_dates[random_demand] = my_instance.Pi_r_z[cheapest_service][service_satellite_route_demand[cheapest_service][0]];

				// update lsp cooperation residuals
				if (my_instance.lsp_per_demand[random_demand] != lsp_per_service[sat_service_per_demand[random_demand][1]]) {
					lsp_residual_allowed_demand_volume[my_instance.lsp_per_demand[random_demand]] = lsp_residual_allowed_demand_volume[my_instance.lsp_per_demand[random_demand]] - my_instance.v_d[random_demand];
				}

				// Now insert the demand in second-tier route
				insert_second_tier_demand(my_instance, my_solution, random_demand, service_satellite_route_demand[cheapest_service][0], service_satellite_route_demand[cheapest_service][1], service_satellite_route_demand[cheapest_service][2]);

				// Update residuals
				int sat_insert = service_satellite_route_demand[cheapest_service][0];
				int specific_route_id_insert = service_satellite_route_demand[cheapest_service][1];

				// update second-tier lsp cooperation residual
				if (my_solution.lsp_per_sat_route[sat_insert][specific_route_id_insert] != my_instance.lsp_per_demand[random_demand]) {
					lsp_residual_allowed_demand_volume_second[my_instance.lsp_per_demand[random_demand]] = lsp_residual_allowed_demand_volume_second[my_instance.lsp_per_demand[random_demand]] - my_instance.v_d[random_demand];
				}

			}

			// Increase iterator
			iterator++;

			// Check if new best solution is found
			if (current_solution_value_ls_dynamically < best_solution_value) {
				best_solution = my_solution;
				std::cout << "New best solution found: Old: " << best_solution_value << " New: " << current_solution_value_ls_dynamically << "ILS iterator : " << perturbation_iterator << std::endl;
				best_solution_value = current_solution_value_ls_dynamically;

				perturbation_with_no_improvement_counter = 0;
			}


			// Stop local search if threshold is not undercut
			if (current_solution_value_ls_dynamically > best_solution_value + (ls_linear_threshold - 1) *(1 - static_cast<double>(iterator) / iterations)* best_solution_value) {
				//std::cout << "Best: " << best_solution_value << " Current: " << current_solution_value_ls <<  "Iterator " << iterator << std::endl;

				//std::cout << current_solution_value_ls << std::endl;
				//std::cout << best_solution_value + 0.1  * (1 - static_cast<double>(iterator) / iterations) * best_solution_value << std::endl;
				break;
			}

		}


	// save 
	Solution current_solution = my_solution;

	auto lsp_residual_allowed_demand_volume_copy = lsp_residual_allowed_demand_volume;

	auto lsp_residual_allowed_demand_volume_second_copy = lsp_residual_allowed_demand_volume_second;

	auto active_services_copy = active_services;

	auto sat_service_per_demand_copy = sat_service_per_demand;


	int counter = 0;
	do {
		// Perturbate solution.If unrouted_demands is still >0, repeat
		auto unrouted_demands = ils_integrated_perturbation(my_instance, my_solution, active_services, sat_service_per_demand, lsp_residual_allowed_demand_volume, lsp_residual_allowed_demand_volume_second, lsp_per_service, removal_operator_random_probability, insertion_operator_random_probability);


		while (unrouted_demands.size() > 0) {

			my_solution = current_solution;
			lsp_residual_allowed_demand_volume = lsp_residual_allowed_demand_volume_copy;
			lsp_residual_allowed_demand_volume_second = lsp_residual_allowed_demand_volume_second_copy;

			active_services = active_services_copy;
			sat_service_per_demand = sat_service_per_demand_copy;


			std::cout << "Perturbation was not successfull. ILS Iterator" << perturbation_iterator << std::endl;
			unrouted_demands = ils_integrated_perturbation(my_instance, my_solution, active_services, sat_service_per_demand, lsp_residual_allowed_demand_volume, lsp_residual_allowed_demand_volume_second, lsp_per_service, removal_operator_random_probability, insertion_operator_random_probability);

		}

		service_op_cost = evaluat_service_operating_cost(my_solution, my_instance);
		counter++;

		//std::cout << " Service Operating cost =" << service_op_cost << " Best service operating cost = " <<best_service_op_cost << std::endl;

	} while (service_op_cost > first_tier_service_threshold * best_service_op_cost);

	if (service_op_cost < best_service_op_cost) {

		best_service_op_cost = service_op_cost;
	}

	// Increase perturbation iterators
	perturbation_iterator++;
	perturbation_with_no_improvement_counter++;

	}
	my_solution = best_solution;

}




std::vector<int> ils_integrated_perturbation(Instance my_instance, Solution& my_solution, std::vector<int>& active_services, std::vector<std::vector<int>>& sat_service_per_demand, std::vector<double>& lsp_residual_allowed_demand_volume, std::vector<double>& lsp_residual_allowed_demand_volume_second, std::vector<int> lsp_per_service, double removal_operator_random_probability, double insertion_operator_random_probability) {

	// Decide which operator to use
	double rand_num = static_cast<double>(rand()) / RAND_MAX;
	int random_active_service;
	if (rand_num > removal_operator_random_probability) {

		// Worst removal: 
		int min_service;
		double min_utilization = 1.1;
		for (auto& service : active_services) {

			// Determine utilization
			int assigned_demand = 0;
			for (auto& demand : my_instance.D) {
				if (sat_service_per_demand[demand][1] == service) {
				if (sat_service_per_demand[demand][1] == service) 
					assigned_demand = assigned_demand + my_instance.v_d[demand];
				}
			}
			double utilization = static_cast <double> (assigned_demand) / my_instance.u_t[my_instance.t_r[service]];
			if (utilization < min_utilization) {
				min_service = service;
				min_utilization = utilization;
			}
			
		}
		// select service with min utilization
		random_active_service = min_service;

	}
	else {
		// select randomly one of the opened services
		random_active_service = active_services[rand() % active_services.size()];
	}

	// Determine lsp of selected service
	int lsp_of_selected_service = lsp_per_service[random_active_service];

	// Change value of decision variable
	my_solution.y_r[random_active_service] = 0;

	// Adjust the service specific satellite residuals
	my_solution.residual_per_service[random_active_service] = my_instance.u_t[my_instance.t_r[random_active_service]];
	for (auto& service_satellite : my_instance.Z_r[random_active_service]) {
		for (int service_period = my_instance.Pi_r_z[random_active_service][service_satellite]; service_period <= my_instance.Pi_r_z[random_active_service][service_satellite] + my_instance.servicetime; service_period++) {
			my_solution.a_z_p_residual[service_satellite][service_period] = my_solution.a_z_p_residual[service_satellite][service_period] + 1;
			my_solution.a_z_p_m_residual[service_satellite][service_period][my_instance.m_r[random_active_service]] = my_solution.a_z_p_m_residual[service_satellite][service_period][my_instance.m_r[random_active_service]] + 1;
		}
	}

	// delete random_active service from vector
	auto it = std::find(active_services.begin(), active_services.end(), random_active_service);

	// If the element is found, remove it using erase()
	if (it != active_services.end()) {
		active_services.erase(it);
	}

	// Determine set of unrouted demand and change decision variable
	std::vector<int> unrouted_demands;
	for (auto& demand : my_instance.D) {
		int sum = 0;

		// Wichtig: Nur über Satellites von Service iterieren
		for (auto& satellite : my_instance.Z_r[random_active_service]) {
			if (my_solution.x_d_z_r[demand][satellite][random_active_service] == 1) {
				//std::cout << "Delte demand " << demand << " from first and second-tier solution" << std::endl;
				my_solution.x_d_z_r[demand][satellite][random_active_service] = 0;

				// Adjust residual satellite capacity
				for (int service_periods = my_instance.Pi_r_z[sat_service_per_demand[demand][1]][sat_service_per_demand[demand][0]];service_periods <= my_instance.Pi_r_z[sat_service_per_demand[demand][1]][sat_service_per_demand[demand][0]] + my_instance.servicetime; service_periods++) {
					my_solution.b_z_p_residual[sat_service_per_demand[demand][0]][service_periods] = my_solution.b_z_p_residual[sat_service_per_demand[demand][0]][service_periods] + my_instance.v_d[demand];
				}


				// Adjust residual capacities first-tier
				if (my_instance.lsp_per_demand[demand] != lsp_per_service[random_active_service]) {
					lsp_residual_allowed_demand_volume[my_instance.lsp_per_demand[demand]] = lsp_residual_allowed_demand_volume[my_instance.lsp_per_demand[demand]] + my_instance.v_d[demand];
					//std::cout << "For LSP " << lsp_per_demand[demand] << " reduction by " << my_instance.v_d[demand] << std::endl;
				}

				// adjust residuals second-tier
				int sat = my_solution.demand_sat_route_position[demand][0];
				int specific_route_id = my_solution.demand_sat_route_position[demand][1];

				// if lsp is not the same, increase the residual
				if (my_solution.lsp_per_sat_route[sat][specific_route_id] != my_instance.lsp_per_demand[demand]) {
					lsp_residual_allowed_demand_volume_second[my_instance.lsp_per_demand[demand]] = lsp_residual_allowed_demand_volume_second[my_instance.lsp_per_demand[demand]] + my_instance.v_d[demand];
				}

				// delete and add to unrouted_demands
				delete_second_tier_demand(my_instance, my_solution, demand, satellite);
				unrouted_demands.push_back(demand);

			}
		}
	}

	// copy unrouted demands
	auto unrouted_demands_duplicate = unrouted_demands;


	// Repair solution. Try to route via other opened services
	for (auto& demand : unrouted_demands_duplicate) {
		int cheapest_service = 9999;
		int cheapest_service_satellite_insertion_costs = 9999;
		int cheapest_satellite = 9999;
		int cheapest_route_id = 9999;
		int cheapest_demand_id = 9999;


		for (auto& service : active_services) {
			//std::cout << "Now check currently opened service: " << service << std::endl;
			int service_insertion_costs = my_instance.f_d_e[demand][my_instance.e_r[service]];
			if (service == random_active_service) {
				//std::cout << "Service is the randomly choose service" << std::endl;
				continue;
			}

			// Check whether demand can be routed through service 
			// Start time constraint
			if (my_instance.start_r[service] < my_instance.ba_d[demand]) {
				continue;
			}

			// Service capacity
			if (my_solution.residual_per_service[service] < my_instance.v_d[demand]) {
				continue;
			}

			// Cooperation intentisty constraint 
			if (my_instance.lsp_per_demand[demand] != lsp_per_service[service] && lsp_residual_allowed_demand_volume[my_instance.lsp_per_demand[demand]] - my_instance.v_d[demand] < 0) {
				continue;
			}


			// Satellite constraint
			std::vector<int> allowed_satellites;
			for (auto& satellite : my_instance.Z_r[service]) {
				//std::cout << "satellite: " << satellite << std::endl;

				// Time violation for commuting tours
				if (my_instance.Pi_r_z[service][satellite] >= my_instance.b_d[demand] - my_instance.p_z_d[satellite][demand]) {
					//std::cout << "Time violation of service " << selected_service << " at satellite " << satellite << " for demand " << my_instance.D_int_map[demand] << std::endl;
					continue;
				}

				bool satellite_freight_feasibility = true;
				for (int period = my_instance.Pi_r_z[service][satellite]; period <= my_instance.Pi_r_z[service][satellite] + my_instance.servicetime; period++) {
					if (my_solution.b_z_p_residual[satellite][period] < my_instance.v_d[demand]) {
						satellite_freight_feasibility = false;
						break;
					}
				}

				if (satellite_freight_feasibility == true) {
					//std::cout << "Satellite has enough capacity" << std::endl;
					allowed_satellites.push_back(satellite);
					//std::cout << "Satellite " << satellite << " is allowed" << std::endl;
				}
			}


			// Check the insertion costs for each satellite and save the cheapest
			for (auto& sat : allowed_satellites) {

				auto satellite_insertion_vector = determine_insertion_costs(my_instance, my_solution, demand, sat, my_instance.Pi_r_z[service][sat], lsp_residual_allowed_demand_volume_second);
				auto satellite_insertion_costs = satellite_insertion_vector[0];

				//std::cout << "Insertion cost for satellite" << sat << " is " << satellite_insertion_costs << " Route id: " << satellite_insertion_vector[1] << " demand id: " << satellite_insertion_vector[2] << std::endl;

				if (service_insertion_costs + satellite_insertion_costs < cheapest_service_satellite_insertion_costs) {

					//std::cout << "New best insertion found " << std::endl;
					cheapest_service = service;
					cheapest_satellite = sat;
					cheapest_route_id = satellite_insertion_vector[1];
					cheapest_demand_id = satellite_insertion_vector[2];
					cheapest_service_satellite_insertion_costs = service_insertion_costs + satellite_insertion_costs;
				}

			}

		}

			if (cheapest_service == 9999) {
				//std::cout << "No service where demand " << demand << "can be inserted" << std::endl;
			}

			// if demnad ca be routed through other service -> insert it at cheapest service
			else {
				//std::cout << "Demand " << demand << "can be inserted in service " << cheapest_service << " and satellite " << cheapest_satellite << " with insertin costs " << cheapest_service_satellite_insertion_costs << std::endl;

				// Insert first-tier solution
				my_solution.x_d_z_r[demand][cheapest_satellite][cheapest_service] = 1;
				sat_service_per_demand[demand][0] = cheapest_satellite;
				sat_service_per_demand[demand][1] = cheapest_service;

				my_solution.residual_per_service[cheapest_service] = my_solution.residual_per_service[cheapest_service] - my_instance.v_d[demand];

				// Adjust residual satellite capacity
				for (int service_periods = my_instance.Pi_r_z[sat_service_per_demand[demand][1]][sat_service_per_demand[demand][0]];service_periods <= my_instance.Pi_r_z[sat_service_per_demand[demand][1]][sat_service_per_demand[demand][0]] + my_instance.servicetime; service_periods++) {
					my_solution.b_z_p_residual[sat_service_per_demand[demand][0]][service_periods] = my_solution.b_z_p_residual[sat_service_per_demand[demand][0]][service_periods] - my_instance.v_d[demand];
				}

				// adjust release date
				my_solution.release_dates[demand] = my_instance.Pi_r_z[cheapest_service][cheapest_satellite];


				// Adjust residuals
				if (my_instance.lsp_per_demand[demand] != lsp_per_service[cheapest_service]) {
					lsp_residual_allowed_demand_volume[my_instance.lsp_per_demand[demand]] = lsp_residual_allowed_demand_volume[my_instance.lsp_per_demand[demand]] - my_instance.v_d[demand];
					//std::cout << "For LSP " << my_instance.lsp_per_demand[demand] << " reduction by " << my_instance.v_d[demand] << std::endl;
				}

				// Insert second-tier solution
				insert_second_tier_demand(my_instance, my_solution, demand, cheapest_satellite, cheapest_route_id, cheapest_demand_id);

				// Adjust residuals
				// if lsp is not the same, decrease the residual
				if (my_solution.lsp_per_sat_route[cheapest_satellite][cheapest_route_id] != my_instance.lsp_per_demand[demand]) {
					lsp_residual_allowed_demand_volume_second[my_instance.lsp_per_demand[demand]] = lsp_residual_allowed_demand_volume_second[my_instance.lsp_per_demand[demand]] - my_instance.v_d[demand];
				}


				// delete it from unrouted_demands
				// Find the position of the element to be removed
				auto it = std::find(unrouted_demands.begin(), unrouted_demands.end(), demand);

				// If the element is found, remove it using erase()
				if (it != unrouted_demands.end()) {
					unrouted_demands.erase(it);
				}
			}


	}



	// Determine of the service must be of the specific lsp
	bool specific_service = false;
	int cumulated_demand = 0;
	// Determine residual capacity of current lsp
	for (auto& demand : unrouted_demands) {
		if (my_instance.lsp_per_demand[demand] == lsp_of_selected_service) {
			cumulated_demand = cumulated_demand + my_instance.v_d[demand];
		}
	}
	if (cumulated_demand > lsp_residual_allowed_demand_volume[lsp_of_selected_service]) {
		specific_service = true;
		//std::cout << "LSP specific service is necessary" << std::endl;

	}

	while (unrouted_demands.size() > 0) {
	// 1. Determine feasible services
	std::vector<int> candidate_service;
	for (auto& service : my_instance.R) {
		// check if service r is not used already
		if (my_solution.y_r[service] == true) {
			//std::cout << "Service " << service << " is already selected, therefore continue with next servcie" << std::endl;
			continue;
		}

		if (specific_service == true) {
			if (lsp_per_service[service] != lsp_of_selected_service) {
				//std::cout << "We need lsp specific service " << service << std::endl;
				continue;
			}
		}
		//std::cout << "Service " << service << std::endl;

		// Set feasibility to true
		bool fleet_size_feasibility = true;

		// Check fleet size
		int cdc = my_instance.e_r[service];

		int vehicle_type = my_instance.t_r[service];

		// Loop over all periods 
		// Wichtig: Hier auch dynamisch lösen
		for (int period = my_instance.start_r[service]; period <= my_instance.end_r[service]; period++) {

			double sum = 0;

			// Wichtig: Das noch besser über Instanzengenerierung regeln
			if (period >= my_instance.P.size()) {
				continue;
			}

			for (auto& services_subset : my_instance.R_p_e_t[period][cdc][vehicle_type]) {

				if (my_solution.y_r[services_subset] == true && my_instance.t_r[services_subset] == vehicle_type) {
					sum = sum + 1;
				}
			}

			// If sum +1 > available vehicles, feasibility = false
			if (sum + 1> my_instance.n_e_t[cdc][vehicle_type] ) {

				//std::cout << "Service " << service << "fleetsize not feasible"  << std::endl;
				fleet_size_feasibility = false;

			}
		}

		// Check satellite capacity constraints
		bool satellite_feasibility = true;
		
		for (auto& satellite : my_instance.Z_r[service]) {

			bool skip_outer_loop = false;
			//for(int period = my_instance.start_r[service]; period <= my_instance.end_r[service]; period++) {
			for(int period = my_instance.Pi_r_z[service][satellite] ; period <= my_instance.Pi_r_z[service][satellite] + my_instance.servicetime; period++) {
				if (skip_outer_loop) {
					//std::cout << "Skip" << std::endl;
					continue; // Skip to the next iteration of the outer loop
				}

				// Check feasibility, if false, then skip outer loop
				if (my_solution.a_z_p_residual[satellite][period] < 1 || my_solution.a_z_p_m_residual[satellite][period][my_instance.m_r[service]] < 1) {

					//std::cout << "Service " << service << "satellite not feasible. Rest capacity is:" << my_solution.a_z_p_residual[satellite][period] << " and per mode: " << my_solution.a_z_p_m_residual[satellite][period][my_instance.m_r[service]] << std::endl;
					satellite_feasibility = false;
					//std::cout << "Satellite in infeasible" << std::endl;
					skip_outer_loop = true;;
				}
			}
		}

		// If satellite and fleet size are feasible, push back
		if (satellite_feasibility == true && fleet_size_feasibility == true) {
			candidate_service.push_back(service);
		}
		else {
			//std::cout << "Service " << service<< " is infeasible" << std::boolalpha << "Satellite: " << satellite_feasibility << " fleet size: " << fleet_size_feasibility << std::endl;
		}
	}

	// Stop and make another perturbation if size ==0
	if (candidate_service.size() == 0) {
		//std::cout << "No service can be opened" << std::endl;
		break;
	}


	int selected_service;
	double rand_num = static_cast<double>(rand()) / RAND_MAX;

	// Choose insertion operator depending on rand_num
	if (rand_num >  insertion_operator_random_probability) {


		int maxcounter = 0;
		std::map <int, int> Service_counter_map;

		for (auto& candidate : candidate_service) {
			int counter = 0;
			for (auto& dem : unrouted_demands) {
				// Time feasibility
				if (my_instance.start_r[candidate] < my_instance.ba_d[dem]) {
					continue;
				}
				for (auto& sat : my_instance.Z) {
					// Time violation
					if (my_instance.Pi_r_z[candidate][sat] >= my_instance.b_d[dem] - my_instance.p_z_d[sat][dem]) {
						//std::cout << "Time violation of service " << selected_service << " at satellite " << satellite << " for demand " << my_instance.D_int_map[demand] << std::endl;
						continue;
					}

					counter = counter + my_instance.v_d[dem];
					break;
				}

			}
			if (counter > my_instance.u_t[my_instance.t_r[candidate]]) {
				counter = my_instance.u_t[my_instance.t_r[candidate]];
			}


			//counter = counter / my_instance.u_t[my_instance.t_r[candidate]];

			if (counter > maxcounter) {
				maxcounter = counter;
			}
			//std::cout << "Service " << candidate << " hat utilization " << utilization << std::endl;
			Service_counter_map[candidate] = counter;
		}


		std::vector<int> maxcounterservices;

		for (auto& cand_service : candidate_service) {
			
			if (Service_counter_map[cand_service] == maxcounter) {
				maxcounterservices.push_back(cand_service);
				//std::cout << "Service " << cand_service << " is candidate " << std::endl;
			}
		}


		int random_index = rand() % maxcounterservices.size(); // generate random index
		selected_service = maxcounterservices[random_index]; // accesrandom_index]s element at random index

	}

	else {

		//std::cout << "Random Service selected" << std::endl;
		// randomly open a feasible service
		int random_index = rand() % candidate_service.size(); // generate random index
		selected_service = candidate_service[random_index]; // accesrandom_index]s element at random index

	}

	//std::cout << "Service " << selected_service << " is opened " << std::endl;

	// change decision variable value
	my_solution.y_r[selected_service] = true;

	//std::cout << "Opened Service :" << selected_service << std::endl;

	active_services.push_back(selected_service);

	// adjust residuals
	for (auto& service_satellite : my_instance.Z_r[selected_service]) {
		for (int service_period = my_instance.Pi_r_z[selected_service][service_satellite]; service_period <= my_instance.Pi_r_z[selected_service][service_satellite] + my_instance.servicetime; service_period++) {
			my_solution.a_z_p_residual[service_satellite][service_period] = my_solution.a_z_p_residual[service_satellite][service_period] - 1;
			my_solution.a_z_p_m_residual[service_satellite][service_period][my_instance.m_r[selected_service]] = my_solution.a_z_p_m_residual[service_satellite][service_period][my_instance.m_r[selected_service]] - 1;
		}
	}

	// Initialize service capacity
	int rest_capacity = my_instance.u_t[my_instance.t_r[selected_service]];
	auto unrouted_demands_duplicate2 = unrouted_demands;


	for (auto& demand : unrouted_demands_duplicate2) {

		if (my_instance.start_r[selected_service] < my_instance.ba_d[demand]) {
			continue;
		}

		// Capacity constraints
		if (rest_capacity < my_instance.v_d[demand]) {
			//std::cout << "Service " << service << " has not enough capacity. Nontinue with next " << std::endl;
			continue;
		}

		// Cooperation intentisty constraint 
		if (my_instance.lsp_per_demand[demand] != lsp_per_service[selected_service] && lsp_residual_allowed_demand_volume[my_instance.lsp_per_demand[demand]] - my_instance.v_d[demand] < 0) {
			continue;
		}

		// Satellite constraint
		std::vector<int> allowed_satellites;
		// Wichtig: Hier nur über befahrene Satellites loopen
		for (auto& satellite : my_instance.Z_r[selected_service]) { // Hier wieder nur über befahrene satellites loopen

			// Time violation
			if (my_instance.Pi_r_z[selected_service][satellite] >= my_instance.b_d[demand] - my_instance.p_z_d[satellite][demand]) {
				//std::cout << "Time violation of service " << selected_service << " at satellite " << satellite << " for demand " << my_instance.D_int_map[demand] << std::endl;
				continue;
			}

			// satellite freight feasibility
			bool satellite_freight_feasibility = true;
			for (int period = my_instance.Pi_r_z[selected_service][satellite]; period <= my_instance.Pi_r_z[selected_service][satellite] + my_instance.servicetime; period++) {
				if (my_solution.b_z_p_residual[satellite][period] < my_instance.v_d[demand]) {
					satellite_freight_feasibility = false;
					break;
				}
			}

			if (satellite_freight_feasibility == true) {
				//std::cout << "Satellite has enough capacity" << std::endl;
				allowed_satellites.push_back(satellite);
			}
		}

		//std::cout << "Allowed satellites for demand " << demand << " are:" << std::endl;
		for (auto& sat : allowed_satellites) {
			//std::cout << sat << std::endl;
		}

		if (allowed_satellites.size() == 0) {
			continue;
		}

		//Determine min cost satellite
		int mininmal_cost_satellite;
		int min_cost_route_id;
		int min_cost_demand_position;

		double min_costs = 9999;
		for (auto& satellite : allowed_satellites) {
			auto satellite_insertion_vector = determine_insertion_costs(my_instance, my_solution, demand, satellite, my_instance.Pi_r_z[selected_service][satellite], lsp_residual_allowed_demand_volume_second);

			if (satellite_insertion_vector[0] < min_costs) {
				min_costs = satellite_insertion_vector[0];
				mininmal_cost_satellite = satellite;
				min_cost_route_id = satellite_insertion_vector[1];
				min_cost_demand_position = satellite_insertion_vector[2];
			}
		}



		// Change value of decision variables (first-tier) and recalculate release date
		my_solution.x_d_z_r[demand][mininmal_cost_satellite][selected_service] = 1;
		my_solution.release_dates[demand] = my_instance.Pi_r_z[selected_service][mininmal_cost_satellite];
		sat_service_per_demand[demand][0] = mininmal_cost_satellite;
		sat_service_per_demand[demand][1] = selected_service;
		rest_capacity = rest_capacity - my_instance.v_d[demand];

		// Adjust residuals
		my_solution.residual_per_service[selected_service] = my_solution.residual_per_service[selected_service] - my_instance.v_d[demand];

		// Adjust residual satellite capacity
		for (int service_periods = my_instance.Pi_r_z[sat_service_per_demand[demand][1]][sat_service_per_demand[demand][0]];service_periods <= my_instance.Pi_r_z[sat_service_per_demand[demand][1]][sat_service_per_demand[demand][0]] + my_instance.servicetime; service_periods++) {
			my_solution.b_z_p_residual[sat_service_per_demand[demand][0]][service_periods] = my_solution.b_z_p_residual[sat_service_per_demand[demand][0]][service_periods] - my_instance.v_d[demand];
		}

		// Adjust residuals
		if (my_instance.lsp_per_demand[demand] != lsp_per_service[selected_service]) {
			lsp_residual_allowed_demand_volume[my_instance.lsp_per_demand[demand]] = lsp_residual_allowed_demand_volume[my_instance.lsp_per_demand[demand]] - my_instance.v_d[demand];
			//std::cout << "For LSP " << lsp_per_demand[demand] << " reduction by " << my_instance.v_d[demand] << std::endl;
		}

		// Change value of decision variables (second-tier)
		insert_second_tier_demand(my_instance, my_solution, demand, mininmal_cost_satellite, min_cost_route_id, min_cost_demand_position);

		// Adjusr residuals
		if (my_solution.lsp_per_sat_route[mininmal_cost_satellite][min_cost_route_id] != my_instance.lsp_per_demand[demand]) {
			lsp_residual_allowed_demand_volume_second[my_instance.lsp_per_demand[demand]] = lsp_residual_allowed_demand_volume_second[my_instance.lsp_per_demand[demand]] - my_instance.v_d[demand];
		}

		// remove demand from unrouted_demands
		auto it = std::find(unrouted_demands.begin(), unrouted_demands.end(), demand);

		// If the element is found, remove it using erase()
		if (it != unrouted_demands.end()) {
			unrouted_demands.erase(it);
		}

	}
	}
	return unrouted_demands;
}



