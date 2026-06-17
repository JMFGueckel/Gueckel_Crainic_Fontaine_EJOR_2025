#include <iostream>
#include <fstream>
#include <nlohmann/json.hpp>
#include <vector>
#include <algorithm>
#include <dirent.h>
#include "Structures.h"


// To do:
// Hinterlege für jede route einen LSP  der sie übernimmt
// Falls demand nicht zugeordnet, eröfne Route mit dem passenden LSP


void initialize_second_tier_empty_solution(Instance my_instance, Solution& my_solution) {
	//my_solution.P_z_k.resize(my_instance.Z.size());

	//my_solution.w_d_z_k.resize(my_instance.D.size());


	//for (auto& demand : my_instance.D) {
		//my_solution.w_d_z_k[demand].resize(my_instance.Z.size());
	//}

	//my_solution.w_d_d_k.resize(my_instance.D.size());
	//for (auto& demand : my_instance.D) {
	//	my_solution.w_d_d_k[demand].resize(my_instance.D.size());
	//}


	//my_solution.w_z_d_k.resize(my_instance.Z.size());
	//for (auto& satellite : my_instance.Z) {
	//	my_solution.w_z_d_k[satellite].resize(my_instance.D.size());
	//}

	//std::cout << "Second-tier empty solution successfully defined" << std::endl;
}



void second_tier_construction_heuristic(Instance my_instance, Solution& my_solution, double alpha ,int capacity = 20) {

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


	//initialize_second_tier_empty_solution(my_instance, my_solution);

	std::vector<std::vector<int>> starting_times_per_route;
	std::vector <std::vector<std::vector<int>>> routes_per_satellite;
	routes_per_satellite.resize(my_instance.Z.size());
	starting_times_per_route.resize(my_instance.Z.size());

	std::vector<std::vector<std::vector<int>>> arrival_times_per_satellite;
	arrival_times_per_satellite.resize(my_instance.Z.size());

	std::vector<std::vector<std::vector<int>>> allowed_delay_per_satellite;
	allowed_delay_per_satellite.resize(my_instance.Z.size());


	std::vector<std::vector<int>> lsp_per_sat_route;
	lsp_per_sat_route.resize(my_instance.Z.size());

	

	std::vector<int> release_dates;
	release_dates.resize(my_instance.D.size());
	for (auto& sat : my_instance.Z) {
		for (auto& demand : my_instance.D) {
			for (auto& service : my_instance.R) {
				if (my_solution.x_d_z_r[demand][sat][service] == true) {
					//std::cout << "Demand " << demand << " Satellite " << sat << std::endl;
					release_dates[demand] = my_instance.Pi_r_z[service][sat];
					//std::cout << "Demand " << demand << " released in period " << my_instance.Pi_r_z[service][sat] << " at satellite " << sat << std::endl;
				}
			}
		}
	}

	for (auto& satellite : my_instance.Z) {

		//std::cout << "We start with satellite " << satellite << std::endl;

		// List of routes
		std::vector<int> lsps;
		std::vector<std::vector<int>> routes;
		std::vector<int> starting_period;
		std::vector<std::vector<int>> arrival_times;
		std::vector<std::vector<int>> allowed_delay;


		//std::cout << "Satellite: " << satellite << std::endl;

		std::vector<int> demands;
		std::vector<int> unserved_demands;
		//std::vector<int> release_dates;

		for (auto& demand : my_instance.D) {
			for (auto& service : my_instance.R) {
				if (my_solution.x_d_z_r[demand][satellite][service] == true) {
					//std::cout << "Demand " << demand << std::endl;
					demands.push_back(demand);
					//release_dates.push_back(my_instance.Pi_r_z[service][satellite]);
					unserved_demands.push_back(demand);
					//std::cout << "Demand " << demand << " released in period " << my_instance.Pi_r_z[service][satellite] << " at satellite " << satellite << std::endl;
				}
			}
		}

		if (unserved_demands.size() <= 0) {
			continue;
		}

		while (unserved_demands.size() > 0) {
			// Create an initial solution with an insertion heuristic

			// Start randomly with a customer
			int random_index = rand() % unserved_demands.size();
			int selected_demand;
			selected_demand = unserved_demands[random_index];
			//std::cout << "Demand " << selected_demand << "was selected. Release date: " << release_dates[selected_demand] << std::endl;

			//std::cout << "Route size:" << routes.size() << std::endl;
			// If there is no route, then create commuting tour
			if (routes.size() == 0) {
				//std::cout << " First Commuting tour is created with first customer" << std::endl;
				arrival_times.resize(1);
				routes.resize(1);
				allowed_delay.resize(1);
				starting_period.resize(1);

				arrival_times[0].resize(1);
				routes[0].resize(1);
				allowed_delay[0].resize(1);
				starting_period.resize(1);
				lsps.resize(1);

				routes[0][0] = selected_demand;
				arrival_times[0][0] = release_dates[selected_demand] + my_instance.p_z_d[satellite][selected_demand];
				allowed_delay[0][0] = my_instance.b_d[selected_demand] - arrival_times[0][0];
				starting_period[0] = release_dates[selected_demand];
				lsps[0] = lsp_per_demand[selected_demand];

				//std::cout << "Selected_demand: " << selected_demand << " with release date at satellite: " << release_dates[selected_demand] << " and arrival time " << arrival_times[0][0] << "allowed delay " << allowed_delay[0][0] << std::endl;

				auto it = std::remove(unserved_demands.begin(), unserved_demands.end(), selected_demand);
				unserved_demands.erase(it, unserved_demands.end());
			}
			// Else: Best insertion
			else {

				//std::cout << "Now best insertion " << satellite << std::endl;

				int best_route_id = -1;
				int best_demand_id = -1;
				int best_insertion_costs = 9999999;

				for (int route_id = 0; route_id < routes.size(); route_id++) {

					// Check cooperation feasibility:
					if (lsps[route_id] != lsp_per_demand[selected_demand] && lsp_residual_allowed_demand_volume[lsp_per_demand[selected_demand]] - my_instance.v_d[selected_demand] < 0) {
						continue;
					}

					// Check route capacity
					//std::cout << "Check route capacity" << std::endl;
					int routed_demand = 0;
					for (auto& demand : routes[route_id]) {
						routed_demand = routed_demand + my_instance.v_d[demand];
					}

					if (routed_demand + my_instance.v_d[selected_demand] > capacity) {

						route_id = route_id + 1;
						//std::cout << "Route capacity constraint is violated" << std::endl;
						//std::cout << "Continue with next route" << std::endl;
						continue;
					}
					else {
						//std::cout << "Capacity is enough for " << std::endl;

					}

					//std::cout << "Route size is " << routes[route_id].size() << std::endl;

					// Check feasibility in route position
					for (int demand_id = 0; demand_id <= routes[route_id].size(); demand_id++) {
						//std::cout << "Check demand id: " << demand_id << std::endl;
						bool feasibility = true;


						 
						
						// calculate delay for release date
						int release_delay = max(release_dates[selected_demand] - starting_period[route_id], 0);
						
						int tour_delay=0;
						// calculate delay for tour
						if (demand_id == 0) {
							tour_delay = 2+  my_instance.p_z_d[satellite][selected_demand] + my_instance.p_i_j[selected_demand][routes[route_id][demand_id]] - my_instance.p_z_d[satellite][routes[route_id][demand_id]];
						}
						else if (demand_id == routes[route_id].size()) {
							tour_delay = 0;
						}
						else if (demand_id > routes[route_id].size()) {
							std::cout << "Here must be an error" << std::endl;
						}
						else {
							tour_delay = 2+ my_instance.p_i_j[routes[route_id][demand_id - 1]][selected_demand] + my_instance.p_i_j[selected_demand][routes[route_id][demand_id]] - my_instance.p_i_j[routes[route_id][demand_id - 1]][routes[route_id][demand_id]];
						}
					
						if (tour_delay > 0) {
							//std::cout << "Beweis es kann größer sein" << std::endl;
						}
						//std::cout << "Tour delay is " << tour_delay << " Release delay is " << release_delay << std::endl;
						
						
						// Check own due date restriction
						int due_date = my_instance.b_d[selected_demand];
						if (demand_id == 0) {
							if (due_date < (starting_period[route_id] + release_delay + my_instance.p_z_d[satellite][selected_demand])) {
								//std::cout << "Beg Due date not reachable" << std::endl;
								feasibility = false;
								continue;
							}
						}

						else if (demand_id == routes[route_id].size()) {
							//std::cout << "Due date:" << due_date << " vs. " << release_delay + arrival_times[route_id][demand_id - 1] + my_instance.c_i_j[routes[route_id][demand_id - 1]][selected_demand] << std::endl;
							if (due_date < (release_delay + arrival_times[route_id][demand_id - 1] +2+  my_instance.p_i_j[routes[route_id][demand_id - 1]][selected_demand])) {
								//std::cout << "End Due date not reachable" << std::endl;
								feasibility = false;
								continue;;
							}
						}

						else {
							if (due_date < (release_delay + arrival_times[route_id][demand_id - 1] +  my_instance.servicetime_second +  my_instance.p_i_j[routes[route_id][demand_id - 1]][selected_demand])) {
								//std::cout << "Mid Due date not reachable" << std::endl;
								feasibility = false;
								continue;;
							}
						}

						// Determine feasibility
						for (int inner_index = 0; inner_index < routes[route_id].size(); inner_index++) {
							//std::cout << "Feasibility test for index " << inner_index << std::endl;
							if (inner_index < demand_id) {
								if (allowed_delay[route_id][inner_index] < release_delay) {
									//std::cout << "No feasibility. Release delay:" << release_delay << std::endl;
									feasibility = false;
									break;
								}
								else {
									//std::cout << " Release date check successfull" << std::endl;
									//std::wcout << "Release delay =" << release_delay << " allowed delay=" << allowed_delay[route_id][inner_index] << std::endl;
								}
							}

							else if (inner_index >= demand_id) {
								//std::cout << "We are in this elseif" << std::endl;
								//std::cout << "allowed_delay[route_id].site() = " << allowed_delay[route_id].size() << std::endl;
								if (allowed_delay[route_id][inner_index] < (release_delay + tour_delay)) {
									//std::cout << "No feasibility tour" << std::endl;
									feasibility = false;
									break;
								}

								else {
									//std::cout << " Tour delay check successfull" << std::endl;
									//std::wcout << "Release_delay=" << release_delay << " tour delay=" << tour_delay << "allowed_delay=" << allowed_delay[route_id][inner_index] << std::endl;
								}
							}
							else {
								//std::cout << "We are never here" << std::endl;
								continue;
							}

						}

						if (feasibility == true) {
							//std::cout << " Feasibility is " << feasibility << std::endl;
							double insertion_costs;

							if (demand_id == 0) {
								insertion_costs = my_instance.c_z_d[satellite][selected_demand] + my_instance.c_i_j[selected_demand][routes[route_id][demand_id]] - my_instance.c_z_d[satellite][routes[route_id][demand_id]];
							}
							else if (demand_id == routes[route_id].size()) {
								//std::cout << "Guess we are here " << std::endl;
								insertion_costs = my_instance.c_z_d[satellite][selected_demand] + my_instance.c_i_j[routes[route_id][demand_id-1]][selected_demand] - my_instance.c_z_d[satellite][routes[route_id][demand_id-1]];

							}
							else if (demand_id > routes[route_id].size()) {
								//std::cout << "Error #####################" << std::endl;
							}
							else {
								insertion_costs = my_instance.c_i_j[routes[route_id][demand_id - 1]][selected_demand] + my_instance.c_i_j[selected_demand][routes[route_id][demand_id]] - my_instance.c_i_j[routes[route_id][demand_id - 1]][routes[route_id][demand_id]];
							}

							//std::cout << "Insertion costs are calculated" << std::endl;
							//std::cout << "Insertion costs are " << insertion_costs << std::endl;

							// If insertion costs smaller than best insertion costs, 
							if (insertion_costs < best_insertion_costs) {
								best_insertion_costs = insertion_costs;
								best_route_id = route_id;
								best_demand_id = demand_id;
								
							}
						}

					}

				}

				// if insertion_costs are not defined -> make commuting tour
				if (best_demand_id == -1) {
					//std::cout << " Commuting tour is created with" << std::endl;
					arrival_times.resize(arrival_times.size() + 1);
					routes.resize(routes.size() + 1);
					allowed_delay.resize(allowed_delay.size() + 1);
					starting_period.resize(starting_period.size() + 1);
					lsps.resize(lsps.size()+1);

					arrival_times[arrival_times.size() - 1].resize(1);
					routes[routes.size() - 1].resize(1);
					allowed_delay[allowed_delay.size() - 1].resize(1);


					routes[routes.size() - 1][0] = selected_demand;
					arrival_times[arrival_times.size() - 1][0] = release_dates[selected_demand] + my_instance.p_z_d[satellite][selected_demand];
					allowed_delay[allowed_delay.size() - 1][0] = my_instance.b_d[selected_demand] - arrival_times[arrival_times.size() - 1][0];
					starting_period[starting_period.size() - 1] = release_dates[selected_demand];
					lsps[lsps.size() - 1] = lsp_per_demand[selected_demand];

					//std::cout << "Selected_demand: " << selected_demand << " with release date at satellite: " << release_dates[selected_demand] << " and arrival time " << arrival_times[arrival_times.size() - 1][0] << "allowed delay " << allowed_delay[allowed_delay.size() - 1][0] << std::endl;
					auto it = std::remove(unserved_demands.begin(), unserved_demands.end(), selected_demand);
					unserved_demands.erase(it, unserved_demands.end());
				}

				else {
					// else insert where costs are minimal 
					//std::cout << "Best demand id=" << best_demand_id <<" Tour length=" << routes[best_route_id].size() << std::endl;
					//std::cout << "Insert where costs are minimal " << std::endl;
					routes[best_route_id].insert(routes[best_route_id].begin() + best_demand_id, selected_demand);
					arrival_times[best_route_id].resize(arrival_times[best_route_id].size() + 1);
					allowed_delay[best_route_id].resize(allowed_delay[best_route_id].size() + 1);
					auto it = std::remove(unserved_demands.begin(), unserved_demands.end(), selected_demand);
					unserved_demands.erase(it, unserved_demands.end());

					// If city freighter is from another lsps, update residual
					if (lsps[best_route_id] != lsp_per_demand[selected_demand]) {
						lsp_residual_allowed_demand_volume[lsp_per_demand[selected_demand]] = lsp_residual_allowed_demand_volume[lsp_per_demand[selected_demand]] - my_instance.v_d[selected_demand];
					}
				
				
					// recalculate the characteristics of the route
					//std::cout << "Recalculate the route characteristics" << std::endl;

					//std::cout << "Best route id:" << best_route_id << std::endl;
					//std::cout << "Starting period length " << starting_period.size() << std::endl;
					starting_period[best_route_id] = max(release_dates[selected_demand], starting_period[best_route_id]);
				
					//std::cout << "Bis hierhin geschafft" << std::endl;
					int arrival_time = starting_period[best_route_id];
					for (int index = 0; index < arrival_times[best_route_id].size(); index++) {
						//std::cout << "for loop with index " << index << std::endl;
						if (index == 0) {
							arrival_time = arrival_time + my_instance.p_z_d[satellite][routes[best_route_id][index]];
							arrival_times[best_route_id][index] = arrival_time;
							if (my_instance.b_d[routes[best_route_id][index]] - arrival_time < 0) {
								std::cout << "Heeeeeeeeeeeeeee" << std::endl;
							}
							allowed_delay[best_route_id][index] = my_instance.b_d[routes[best_route_id][index]] - arrival_time;
							arrival_time = arrival_time + my_instance.servicetime_second; // Wichtig: Hier noch Servicezeit rein
						}
						else {
							//std::cout << "arrival time " << arrival_time << std::endl;
							//std::cout << "Routes size =" << routes.size() << "Best route id= " << best_route_id << std::endl;
							//std::cout << " Best route size=" << routes[best_route_id].size() << std::endl;
							int first_number = routes[best_route_id][index-1];
							int second_number = routes[best_route_id][index];
							//std::cout << "First number" << first_number << " second number " << second_number << std::endl;
							//std::cout << "First " << my_instance.c_i_j[routes[best_route_id][index-1]][routes[best_route_id][index]] << std::endl;
							
							//std::cout << "Best route id" << best_route_id << std::endl;

							//std::cout << "route position" << index << std::endl;

							arrival_time = arrival_time + my_instance.p_i_j[routes[best_route_id][index-1]][routes[best_route_id][index]];
							arrival_times[best_route_id][index] = arrival_time;

							allowed_delay[best_route_id][index] = my_instance.b_d[routes[best_route_id][index]] - arrival_time;
							if (my_instance.b_d[routes[best_route_id][index]] - arrival_time < 0) {
								//std::cout << "Allowed delay" << allowed_delay[best_route_id][index] << std::endl;
								std::cout << "Heeeeeeeeeeeeeee" << std::endl;
							}
							arrival_time = arrival_time + my_instance.servicetime_second; // Wichtig: Hier noch Servicezeit rein
						}
					}
				}
				
			}
		}
		routes_per_satellite[satellite] = routes;
		starting_times_per_route[satellite] = starting_period;
		arrival_times_per_satellite[satellite] = arrival_times;
		allowed_delay_per_satellite[satellite] = allowed_delay;
		lsp_per_sat_route[satellite] = lsps; 

	}

	std::vector<int> release_dates2;
	release_dates2.resize(my_instance.D.size());
	for (auto& sat : my_instance.Z) {
		for (auto& demand : my_instance.D) {
			for (auto& service : my_instance.R) {
				if (my_solution.x_d_z_r[demand][sat][service] == true) {
					//std::cout << "Demand " << demand << " Satellite " << sat << std::endl;
					release_dates2[demand] = my_instance.Pi_r_z[service][sat];
					//std::cout << "Demand " << demand << " released in period " << my_instance.Pi_r_z[service][sat] << " at satellite " << sat << std::endl;
				}
			}
		}
	}

	// Determine decision variables
	//my_solution.routes_per_satellite.resize(routes_per_satellite.size());
	my_solution.routes_per_satellite = routes_per_satellite;
	my_solution.start_time_sat_route = starting_times_per_route;
	my_solution.arrival_time_sat_route_id = arrival_times_per_satellite;
	my_solution.lsp_per_sat_route = lsp_per_sat_route;

	my_solution.demand_sat_route_position.resize(my_instance.D.size());
	for (auto& demand : my_instance.D) {
		my_solution.demand_sat_route_position[demand].resize(3);

		for (auto& satellite : my_instance.Z) {
			for (int route_id = 0; route_id < my_solution.routes_per_satellite[satellite].size(); route_id++) {
				for (int demand_id = 0; demand_id < my_solution.routes_per_satellite[satellite][route_id].size(); demand_id++) {
					if (my_solution.routes_per_satellite[satellite][route_id][demand_id] == demand) {
						my_solution.demand_sat_route_position[demand][0] = satellite;
						my_solution.demand_sat_route_position[demand][1] = route_id;
						my_solution.demand_sat_route_position[demand][2] = demand_id;
					}
				}
			}
		}
	}
	
	

	//std::cout << "Outprint second-tier routing" << std::endl;
	for (auto& satellite : my_instance.Z) {
		for (int i = 0; i < my_solution.lsp_per_sat_route[satellite].size(); i++) {
			//std::cout << "Satellite: " << satellite << " Route: " << i << " LSP: " << my_solution.lsp_per_sat_route[satellite][i] << std::endl;
		}
	}

	//std::cout << "Outprint second-tier routing" << std::endl;
	for (auto& satellite : my_instance.Z) {
		for (int i = 0; i < my_solution.lsp_per_sat_route[satellite].size(); i++) {
			//std::cout << "Satellite: " << satellite << " Route: " << i << " LSP: " << my_solution.lsp_per_sat_route[satellite][i] << std::endl;

		}
		//std::cout << "Demands that are assigned to" << std::endl;
		for (int route = 0; route < my_solution.routes_per_satellite[satellite].size(); route++) {
			//std::cout << "Route " << route << std::endl;
			for (auto& demand : my_solution.routes_per_satellite[satellite][route]) {
				//std::cout << " Demand " << demand << " LSP " << lsp_per_demand[demand] << std::endl;
			}
		}
	}

	for (auto& lsp : my_instance.N) {
		//std::cout << " LSP:" << lsp << "residual: " << lsp_residual_allowed_demand_volume[lsp] << std::endl;
	}



}





double delete_second_tier_demand(Instance my_instance, Solution& my_solution, int demand, int satellite) {

	// initialize cost savings
	double cost_savings;

	// Determine route_id and position
	int route_id = my_solution.demand_sat_route_position[demand][1];
	int position = my_solution.demand_sat_route_position[demand][2];


	// delete the demand from the route
	auto it = std::find(my_solution.routes_per_satellite[satellite][route_id].begin(), my_solution.routes_per_satellite[satellite][route_id].end(), demand);
	if (it != my_solution.routes_per_satellite[satellite][route_id].end()) {
		my_solution.routes_per_satellite[satellite][route_id].erase(it);
	}


	// Check whether the route is deleted. The route is deleted, if size ==0
	bool route_deleted = false;
	if (my_solution.routes_per_satellite[satellite][route_id].size() == 0) {

		// Adjust the route_id of all demands from routes with higher i if route i deleted
		if (route_id + 1 < my_solution.routes_per_satellite[satellite].size()) {
			for (int higher_route_id = route_id + 1; higher_route_id < my_solution.routes_per_satellite[satellite].size(); higher_route_id++) {

				for (auto& higher_demand : my_solution.routes_per_satellite[satellite][higher_route_id]) {
					my_solution.demand_sat_route_position[higher_demand][1] = my_solution.demand_sat_route_position[higher_demand][1] - 1;
				}
			}
		}

		// Adjust the second-tier solution
		my_solution.routes_per_satellite[satellite].erase(my_solution.routes_per_satellite[satellite].begin() + route_id);

		my_solution.arrival_time_sat_route_id[satellite].erase(my_solution.arrival_time_sat_route_id[satellite].begin() + route_id);

		my_solution.start_time_sat_route[satellite].erase(my_solution.start_time_sat_route[satellite].begin() + route_id);

		my_solution.lsp_per_sat_route[satellite].erase(my_solution.lsp_per_sat_route[satellite].begin() + route_id);

		route_deleted = true;
		cost_savings = my_instance.c_z_d[satellite][demand] * 2;
	}

	// Dieses If-else kann noch effizienter gelöst werden
	if (route_deleted == true) {

		// make nothing
		

	}
	// If route is not deleted, adjust the time
	else {
		auto& route_position = my_solution.demand_sat_route_position[demand][2];

		// determine cost savings for all cases
		if (route_position ==0) {

			cost_savings = my_instance.c_z_d[satellite][demand] + my_instance.c_i_j[demand][my_solution.routes_per_satellite[satellite][route_id][0]] - my_instance.c_z_d[satellite][my_solution.routes_per_satellite[satellite][route_id][0]];


		}
		else if ((route_position == my_solution.routes_per_satellite[satellite][route_id].size())) {

			cost_savings = my_instance.c_z_d[satellite][demand] + my_instance.c_i_j[my_solution.routes_per_satellite[satellite][route_id][my_solution.routes_per_satellite[satellite][route_id].size() - 1]][demand] - my_instance.c_z_d[satellite][my_solution.routes_per_satellite[satellite][route_id][my_solution.routes_per_satellite[satellite][route_id].size() - 1]];
		}
		else {

			cost_savings = my_instance.c_i_j[my_solution.routes_per_satellite[satellite][route_id][route_position - 1]][demand] + my_instance.c_i_j[demand][my_solution.routes_per_satellite[satellite][route_id][route_position]] - my_instance.c_i_j[my_solution.routes_per_satellite[satellite][route_id][route_position - 1]][my_solution.routes_per_satellite[satellite][route_id][route_position]];
				
		}

		
		// Recalculate the route positions of all demands that are in the same route
		for (auto& further_demand : my_solution.routes_per_satellite[satellite][route_id]) {
			if (my_solution.demand_sat_route_position[further_demand][2] > my_solution.demand_sat_route_position[demand][2]) {

				// Move them further
				my_solution.demand_sat_route_position[further_demand][2] = my_solution.demand_sat_route_position[further_demand][2] - 1;
			}
		}

		// Hier Ifelse anders machen
		if (my_solution.start_time_sat_route[satellite][route_id] > my_solution.release_dates[demand]) {
			//std::cout << " we can continue" << std::endl;
		}
		else {

			// Check whether we have to adjust the start time
			int latest_release_date = 0;
			for (auto& demand : my_solution.routes_per_satellite[satellite][route_id]) {
				if (my_solution.release_dates[demand] > latest_release_date) {

					latest_release_date = my_solution.release_dates[demand];
				}
			}
			//std::cout << "Latest release date:" << latest_release_date << std::endl;
			my_solution.start_time_sat_route[satellite][route_id] = latest_release_date;
		}


		// Time recalculation
		my_solution.arrival_time_sat_route_id.resize(my_solution.routes_per_satellite.size());

		// resize the arrival times vector
		int current_time = my_solution.start_time_sat_route[satellite][route_id];

		for (int demand_id = 0; demand_id < my_solution.routes_per_satellite[satellite][route_id].size(); demand_id++) {

			if (demand_id == 0) {
				current_time = current_time + my_instance.p_z_d[satellite][my_solution.routes_per_satellite[satellite][route_id][demand_id]];
				my_solution.arrival_time_sat_route_id[satellite][route_id][demand_id] = current_time;
			}
			else {
				current_time = current_time + my_instance.p_i_j[my_solution.routes_per_satellite[satellite][route_id][demand_id - 1]][my_solution.routes_per_satellite[satellite][route_id][demand_id]] + my_instance.servicetime_second;
				my_solution.arrival_time_sat_route_id[satellite][route_id][demand_id] = current_time;
				if (current_time > my_instance.b_d[my_solution.routes_per_satellite[satellite][route_id][demand_id]]) {
					//std::cout << "Fehler, Zeiten infeasible" << " Demand_id = " << demand_id << " Route_id = " << route << "Current time: " << current_time << " arrival time" << my_solution.arrival_time_sat_route_id[satellite][route][demand_id] << std::endl;
				}
			}
		}

	}
	return cost_savings;

}

void insert_second_tier_demand(Instance my_instance, Solution& my_solution, int demand, int satellite, int route_id, int position) {




	
	// Check whether the tour is a commuting tour
	if (route_id == my_solution.routes_per_satellite[satellite].size()) {

		// resize the routes and adjust
		my_solution.routes_per_satellite[satellite].resize(my_solution.routes_per_satellite[satellite].size() + 1);
		my_solution.routes_per_satellite[satellite][my_solution.routes_per_satellite[satellite].size() - 1] = { demand };

		my_solution.start_time_sat_route[satellite].resize(my_solution.start_time_sat_route[satellite].size() + 1);
		my_solution.start_time_sat_route[satellite][my_solution.start_time_sat_route[satellite].size() - 1] = my_solution.release_dates[demand];

		my_solution.arrival_time_sat_route_id[satellite].resize(my_solution.arrival_time_sat_route_id[satellite].size() + 1);
		int arrival_time = my_solution.release_dates[demand] + my_instance.p_z_d[satellite][demand];
		my_solution.arrival_time_sat_route_id[satellite][my_solution.arrival_time_sat_route_id[satellite].size() - 1] = { arrival_time };

		my_solution.lsp_per_sat_route[satellite].resize(my_solution.lsp_per_sat_route[satellite].size() + 1);
		my_solution.lsp_per_sat_route[satellite][my_solution.lsp_per_sat_route[satellite].size() - 1] = my_instance.lsp_per_demand[demand];

		my_solution.demand_sat_route_position[demand][0] = satellite;
		my_solution.demand_sat_route_position[demand][1] = route_id;
		my_solution.demand_sat_route_position[demand][2] = position;
		
	}

	// Insert in regular tour
	else if (route_id < my_solution.routes_per_satellite[satellite].size()) {

		// Insert in route
		my_solution.routes_per_satellite[satellite][route_id].insert(my_solution.routes_per_satellite[satellite][route_id].begin() + position, demand);
		my_solution.arrival_time_sat_route_id[satellite][route_id].resize(my_solution.routes_per_satellite[satellite][route_id].size());

		// Check whether starting time must be updated
		if (my_solution.start_time_sat_route[satellite][route_id] < my_solution.release_dates[demand]) {
			//std::cout << " Old start time:" << my_solution.start_time_sat_route[satellite][route_id] << std::endl;
			my_solution.start_time_sat_route[satellite][route_id] = my_solution.release_dates[demand];
			//std::cout << " New start time:" << my_solution.start_time_sat_route[satellite][route_id] << " release:" << my_solution.release_dates[demand] << std::endl;
		}

		// Update the times
		int current_time = my_solution.start_time_sat_route[satellite][route_id];
		for (int demand_index = 0; demand_index < my_solution.arrival_time_sat_route_id[satellite][route_id].size(); demand_index++) {

			if (demand_index == 0) {
				current_time = current_time + my_instance.p_z_d[satellite][my_solution.routes_per_satellite[satellite][route_id][demand_index]];
				my_solution.arrival_time_sat_route_id[satellite][route_id][demand_index] = current_time;

				if (my_solution.arrival_time_sat_route_id[satellite][route_id][demand_index] > my_instance.b_d[my_solution.routes_per_satellite[satellite][route_id][demand_index]]) {
					std::cout << "Fehler: Zeitüberschreitung. Demand: " << my_solution.routes_per_satellite[satellite][route_id][demand_index] << std::endl;
					std::cout << "Arrival: " << my_solution.arrival_time_sat_route_id[satellite][route_id][demand_index] << " Due: " << my_instance.b_d[my_solution.routes_per_satellite[satellite][route_id][demand_index]] << std::endl;
				}
				// Wichtig: Hier am Ende servicezeit rein
				current_time = current_time + my_instance.servicetime_second;

			}
			else {
				//std::cout << "Demand_index=" << demand_index << std::endl;
				int first_demand = my_solution.routes_per_satellite[satellite][route_id][demand_index - 1];
				int second_demand = my_solution.routes_per_satellite[satellite][route_id][demand_index];

				//std::cout << "First demand:" << first_demand << " second demand: " << second_demand << std::endl;
				current_time = current_time + my_instance.p_i_j[my_solution.routes_per_satellite[satellite][route_id][demand_index - 1]][my_solution.routes_per_satellite[satellite][route_id][demand_index]];
				my_solution.arrival_time_sat_route_id[satellite][route_id][demand_index] = current_time;

				if (my_solution.arrival_time_sat_route_id[satellite][route_id][demand_index] > my_instance.b_d[my_solution.routes_per_satellite[satellite][route_id][demand_index]]) {
					std::cout << "Fehler: Zeitüberschreitung. Demand: " << my_solution.routes_per_satellite[satellite][route_id][demand_index] << std::endl;
					std::cout << "Arrival: " << my_solution.arrival_time_sat_route_id[satellite][route_id][demand_index] << " Due: " << my_instance.b_d[my_solution.routes_per_satellite[satellite][route_id][demand_index]] << std::endl;
				}

				// wichtig: Hier am ende servicezeit rein
				current_time = current_time + my_instance.servicetime_second;
			}
		}
		// update own routing info
		my_solution.demand_sat_route_position[demand][0] = satellite;
		my_solution.demand_sat_route_position[demand][1] = route_id;
		my_solution.demand_sat_route_position[demand][2] = position;

		// Recalculate the route positions of all demands that are in te same route. Wichtig. Das könnte effizienter gehen
		for (auto& further_demand : my_solution.routes_per_satellite[satellite][route_id]) {
			if (my_solution.demand_sat_route_position[further_demand][2] >= position) {

				if (further_demand != demand) {
				// Move them one backwards
					my_solution.demand_sat_route_position[further_demand][2] = my_solution.demand_sat_route_position[further_demand][2] + 1;

				}

			}

		}

	}
	else {

		std::cout << "Hier sollte ich nie landen. Fehler!" << std::endl;
	}
}





std::vector<double> determine_insertion_costs(Instance my_instance, Solution my_solution, int demand, int satellite, int release_date, std::vector<double> lsp_residual_allowed_demand_volume) {

	// Initialize values
	int best_route_id = -1;
	int best_demand_id = -1;
	double best_insertion_costs = 9999;


	// Wichtig: Bei Code Optimierung raushauen
	// If release date time_distance > Due date return the initialised values
	//if (release_date + my_instance.p_z_d[satellite][demand] > my_instance.b_d[demand]) {
		//std::cout << "Here i am " << std::endl;
	//	std::vector<double> cost_route_demand{ best_insertion_costs, static_cast<double>(best_route_id), static_cast<double>(best_demand_id) };
	//	return cost_route_demand;
	//}

	// Für alle routen
	for (int route_id = 0; route_id < my_solution.routes_per_satellite[satellite].size(); route_id++) {


		// Check capacity restriction
		// Wichtig: Das könnte man dynamisch lösen, ist aber nicht so wichtig. Doch ist wichtig
		int routed_demand = 0;
		for (auto& other_demand : my_solution.routes_per_satellite[satellite][route_id]) {
			routed_demand = routed_demand + my_instance.v_d[other_demand];
		}

		if (routed_demand + my_instance.v_d[demand] > my_instance.second_tier_capacity) {

			continue;
		}


		// Check cooperation intensity
		if (my_solution.lsp_per_sat_route[satellite][route_id] != my_instance.lsp_per_demand[demand] && lsp_residual_allowed_demand_volume[my_instance.lsp_per_demand[demand]] - my_instance.v_d[demand] < 0) {
			continue;
		}

		// Check time feasibility
		// Check whether start time must be later
		int release_delay = 0;
		if (my_solution.start_time_sat_route[satellite][route_id] < release_date) {
			//std::cout << "Start time must be adjusted: Start:" << my_solution.start_time_sat_route[satellite][route_id] << " release: " << my_solution.release_dates[demand] << std::endl;
			release_delay = release_date - my_solution.start_time_sat_route[satellite][route_id];
		}
		else {
			//std::cout << "Start time ok. Start:" << my_solution.start_time_sat_route[satellite][route_id] << " release: " << release_dates[selected_demand] << std::endl;
		}

		// Check feasibility for own arrival time
		for (int demand_id = 0; demand_id <= my_solution.routes_per_satellite[satellite][route_id].size(); demand_id++) {


			int own_arrival_time;
			if (demand_id == 0) {

				own_arrival_time = my_solution.start_time_sat_route[satellite][route_id] + release_delay + my_instance.p_z_d[satellite][demand];
			}
			else {
				own_arrival_time = my_solution.arrival_time_sat_route_id[satellite][route_id][demand_id - 1] + my_instance.servicetime_second + release_delay + my_instance.p_i_j[my_solution.routes_per_satellite[satellite][route_id][demand_id - 1]][demand];
			}

			//std::cout << "Own arrival time at position " << demand_id << " is " << own_arrival_time;

			if (own_arrival_time > my_instance.b_d[demand]) {
				//std::cout << "Own arrival time at demand_id " << demand_id << " route_id " << route_id << " is " << own_arrival_time << " due date: " << my_instance.b_d[selected_demand] << " Release delay: " << release_delay << " Route start:" << my_solution.start_time_sat_route[satellite][route_id] << " own release date: " << release_dates[selected_demand] <<  std::endl;
				continue;

			}

			//std::cout << "Now check feasibility for all other positions" << std::endl;

			// tour delay
			int tour_delay;

			// calculate delay for tour
			if (demand_id == 0) {
				tour_delay = my_instance.servicetime_second + my_instance.p_z_d[satellite][demand] + my_instance.p_i_j[demand][my_solution.routes_per_satellite[satellite][route_id][demand_id]] - my_instance.p_z_d[satellite][my_solution.routes_per_satellite[satellite][route_id][demand_id]];
				//std::cout << "Demand_id:" << demand_id << " tour delay:" << tour_delay << std::endl;
			}
			else if (demand_id == my_solution.routes_per_satellite[satellite][route_id].size()) {
				tour_delay = 0;
				//std::cout << "Demand_id:" << demand_id << " tour delay:" << tour_delay << std::endl;
			}
			else if (demand_id > my_solution.routes_per_satellite[satellite][route_id].size()) {
				//std::cout << "Here must be an error" << std::endl;
			}
			else {
				tour_delay = my_instance.servicetime_second + my_instance.p_i_j[my_solution.routes_per_satellite[satellite][route_id][demand_id - 1]][demand] + my_instance.p_i_j[demand][my_solution.routes_per_satellite[satellite][route_id][demand_id]] - my_instance.p_i_j[my_solution.routes_per_satellite[satellite][route_id][demand_id - 1]][my_solution.routes_per_satellite[satellite][route_id][demand_id]];
				//std::cout << "Demand_id:" << demand_id << " tour delay:" << tour_delay << std::endl;
			}


			//std::cout << "Now check feasibility for all other customers in the route" << std::endl;

			// Determine feasibility
			bool feasibility = true;
			for (int inner_index = 0; inner_index < my_solution.routes_per_satellite[satellite][route_id].size(); inner_index++) {
				//std::cout << "Feasibility test for index " << inner_index << std::endl;
				if (inner_index < demand_id) {
					if (my_instance.b_d[my_solution.routes_per_satellite[satellite][route_id][inner_index]] - my_solution.arrival_time_sat_route_id[satellite][route_id][inner_index] < release_delay) {
						//std::cout << "Route id: " << route_id << " Demand_id" << demand_id << "No feasibility for inner_index" << inner_index << " Due date : " << my_instance.b_d[my_solution.routes_per_satellite[satellite][route_id][inner_index]] << " Arrival time " << my_solution.arrival_time_sat_route_id[satellite][route_id][inner_index] << " Release delay : " << release_delay << std::endl;
						feasibility = false;
						break;
					}
					else {
						//std::cout << " Release date check successfull" << std::endl;

					}
				}

				else if (inner_index >= demand_id) {
					//std::cout << "We are in this elseif" << std::endl;
					//std::cout << "allowed_delay[route_id].site() = " << allowed_delay[route_id].size() << std::endl;
					if (my_instance.b_d[my_solution.routes_per_satellite[satellite][route_id][inner_index]] - my_solution.arrival_time_sat_route_id[satellite][route_id][inner_index] < (release_delay + tour_delay)) {
						//std::cout << "Route id: " << route_id << " Demand_id" << demand_id << "No feasibility for inner_index" << inner_index << " Due date: " << my_instance.b_d[my_solution.routes_per_satellite[satellite][route_id][inner_index]] << " Arrival time " << my_solution.arrival_time_sat_route_id[satellite][route_id][inner_index] << " Release delay : " << release_delay << " tour delay: " << tour_delay << std::endl;
						feasibility = false;
						break;
					}

					else {
						//std::cout << " Tour delay check successfull" << std::endl;
						//std::wcout << "Release_delay=" << release_delay << " tour delay=" << tour_delay << "allowed_delay=" << allowed_delay[route_id][inner_index] << std::endl;
					}
				}
				else {
					std::cout << "Error" << std::endl;
					continue;
				}
			}



				if (feasibility == true) {
					//std::cout << " Feasibility is " << feasibility << std::endl;
					double insertion_costs;

					if (demand_id == 0) {
						insertion_costs = my_instance.c_z_d[satellite][demand] + my_instance.c_i_j[demand][my_solution.routes_per_satellite[satellite][route_id][demand_id]] - my_instance.c_z_d[satellite][my_solution.routes_per_satellite[satellite][route_id][demand_id]];
					}
					else if (demand_id == my_solution.routes_per_satellite[satellite][route_id].size()) {
						//std::cout << "Guess we are here " << std::endl;
						insertion_costs = my_instance.c_z_d[satellite][demand] + my_instance.c_i_j[my_solution.routes_per_satellite[satellite][route_id][demand_id - 1]][demand] - my_instance.c_z_d[satellite][my_solution.routes_per_satellite[satellite][route_id][demand_id - 1]];

					}
					else if (demand_id > my_solution.routes_per_satellite[satellite][route_id].size()) {
						std::cout << "Error #####################" << std::endl;
					}
					else {
						insertion_costs = my_instance.c_i_j[my_solution.routes_per_satellite[satellite][route_id][demand_id - 1]][demand] + my_instance.c_i_j[demand][my_solution.routes_per_satellite[satellite][route_id][demand_id]] - my_instance.c_i_j[my_solution.routes_per_satellite[satellite][route_id][demand_id - 1]][my_solution.routes_per_satellite[satellite][route_id][demand_id]];
					}

					//std::cout << "Insertion costs are calculated" << std::endl;
					//std::cout << "Insertion costs are " << insertion_costs << std::endl;

					// If insertion costs smaller than best insertion costs, 
					if (insertion_costs < best_insertion_costs) {
						best_insertion_costs = insertion_costs;
						best_route_id = route_id;
						best_demand_id = demand_id;

					}
				}

			}

		}

	

	if (best_route_id == -1) {
		best_route_id = my_solution.routes_per_satellite[satellite].size();
		best_demand_id = 0;
		best_insertion_costs = 2 * my_instance.c_z_d[satellite][demand];
		//std::cout << "Commuting tour created" << std::endl;
		}
		// für alle positionen
		std::vector<double> cost_route_demand{ best_insertion_costs, static_cast<double>(best_route_id), static_cast<double>(best_demand_id) };

		return cost_route_demand;
}
