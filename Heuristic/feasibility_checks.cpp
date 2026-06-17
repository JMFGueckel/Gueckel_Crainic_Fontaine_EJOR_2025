#include <iostream>
#include "Structures.h"


bool check_first_tier_feasibility(Instance my_instance, Solution my_solution, double alpha) {

	bool demand_assignment = true;
	// Check if demand is assigned
	for (auto& demand : my_instance.D) {
		int assignments = 0;
		for (auto& satellite : my_instance.Z) {
			for (auto& service : my_instance.R_d_z[demand][satellite]) {
			//for (auto& service : my_instance.R) {
				if (my_solution.x_d_z_r[demand][satellite][service] == true) {
					assignments = assignments + 1;

					//std::cout << "Demand " << demand << " release period " << my_instance.ba_d[demand] << " Service starts in period " << my_instance.start_r[service] << std::endl;
				}
			}
		}

		if (assignments == 1) {
			//std::cout << "Demand " << demand << " is assigned " << std::endl;
		}
		else {
			demand_assignment = false;
			std::cout << "No feasibility for demand " << demand << std::endl;
			std::cout << "Assignments number = " << assignments << std::endl; 
		}
	}

	// Check the service capacity constraints
	bool service_capacity = true;
	for (auto& service : my_instance.R) {
		int loaded_demand = 0;
		for (auto& satellite : my_instance.Z) {
			for (auto& demand : my_instance.D) {
				loaded_demand = loaded_demand + my_instance.v_d[demand] * my_solution.x_d_z_r[demand][satellite][service];
			}
		}

		if (loaded_demand <= my_solution.y_r[service] * my_instance.u_t[my_instance.t_r[service]]) {
			//std::cout << "Feasibility: Service " << service << "demand load:  " << loaded_demand << "Capacity: " << my_instance.u_t[my_instance.t_r[service]] << std::endl;
		}
		else {
			service_capacity = false;
			std::cout << "Noooooooooooo Feasibility: Service " << service << "demand load:  " << loaded_demand << "Capacity: " << my_instance.u_t[my_instance.t_r[service]] << "Service active?:" << my_solution.y_r[service] << std::endl;
		}
	}

	// Check fleet size capacity constraints
	bool fleet_size_capacity_feasibility = true;
	for (auto& type : my_instance.T) {
		for (auto& cdc : my_instance.E) {
			for (auto& period : my_instance.P) {
				int used_vehicles = 0;
				for (auto& service : my_instance.R_p_e_t[period][cdc][type]) {
					if (my_solution.y_r[service] == 1) {
						used_vehicles = used_vehicles + 1;
					}

				}

				if (used_vehicles > my_instance.n_e_t[cdc][type]) {
					fleet_size_capacity_feasibility = false;
					std::cout << "Fleet size violation " << std::endl;
				}
				//else {
				//	std::cout << " Type " << type << " cdc " << cdc << "period " << period << " Used vehicles " << used_vehicles << std::endl;
				//}

			}
		}
	}

	// Check satellite vehicle capacity constraints
	bool satellite_vehicle_capacity_feasibility = true;
	for (auto& satellite : my_instance.Z) {
		for (auto& period : my_instance.P) {
			int operating_vehicles = 0;
			for (auto& service : my_instance.R_p_z[period][satellite]) {
				if (my_solution.y_r[service] == 1) {
					operating_vehicles = operating_vehicles + 1;
				}
			}
			if (operating_vehicles > my_instance.a_z_p[satellite][period]) {
				satellite_vehicle_capacity_feasibility = false;
				std::cout << "Vehicle violation at satellite " << satellite << " in period " << period << std::endl;
			}
			//else {
			//	std::cout << "Satellite " << satellite << " Period " << period << " Operating vehicles " << operating_vehicles << " Capacity " << my_instance.a_z_p[satellite][period] << std::endl;
			//}
		}
	}

	// Check satellite vehicle capacity constraints per mode
	bool satellite_vehicle_mode_capacity_feasibility = true; 
	for (auto& satellite : my_instance.Z) {
		for (auto& period : my_instance.P) {
			for (auto& mode : my_instance.M) {

				int operating_vehicles = 0;
				for (auto& service : my_instance.R_p_z_m[period][satellite][mode]) {
					if (my_solution.y_r[service] == 1) {
						operating_vehicles = operating_vehicles + 1;
					}
				}
				if (operating_vehicles > my_instance.a_z_p_m[satellite][period][mode]) {
					satellite_vehicle_mode_capacity_feasibility = false;
					std::cout << "Vehicle violation at satellite " << satellite << " in period " << period << "with mode " << mode << std::endl;
				}
				//else {
				//	std::cout << "Satellite " << satellite << " Period " << period << " Mode " << mode <<  " Operating vehicles " << operating_vehicles << " Capacity " << my_instance.a_z_p_m[satellite][period][mode] << std::endl;
				//}
			}
		}
	}

	// Check satellite freight capacity constraints
	bool satellite_freight_capacity_feasibility = true;
	for (auto& satellite : my_instance.Z) {
		for (auto& period : my_instance.P) {
			int operating_freight = 0;
			for (auto& demand : my_instance.D) {
				for (auto& service : my_instance.R_p_z[period][satellite]) {
					operating_freight = operating_freight + my_solution.x_d_z_r[demand][satellite][service] * my_instance.v_d[demand];
				}
			}
			if (operating_freight > my_instance.b_z_p[satellite][period]) {
				satellite_freight_capacity_feasibility = false;
				//std::cout << "Freight violation at satellite " << satellite << " in period " << period << std::endl;
				//std::cout << "Freight " << operating_freight << " Capacity: " << my_instance.b_z_p[satellite][period] << std::endl;
			}
			//else {
			//	std::cout << "Satellite " << satellite << " Period " << period << " Operating freight " << operating_freight << " Capacity " << my_instance.b_z_p[satellite][period] << std::endl;
			//	}
			
		}
	}

	// check cooperation intensity constraints
	bool cooperation_intensity = true;
	for (auto& lsp : my_instance.N) {
		int lower_bound = 0;
		int real_assigned = 0;

		for (auto& demand : my_instance.D_n[lsp]) {
			lower_bound = lower_bound + alpha * my_instance.v_d[demand];
			for (auto& satellite : my_instance.Z) {
				for (auto& service : my_instance.R_n[lsp]) {
					real_assigned = real_assigned + my_instance.v_d[demand] * my_solution.x_d_z_r[demand][satellite][service];

				}
			}
		}

		//std::cout << "LSP: " << lsp << " Lower Bound: " << lower_bound << " Real assigned: " << real_assigned << std::endl;
		if (lower_bound > real_assigned) {
			cooperation_intensity = false;
		}
	}


	if (demand_assignment == true 
		&& service_capacity == true
		&& fleet_size_capacity_feasibility == true
		&& satellite_vehicle_capacity_feasibility == true
		&& cooperation_intensity == true
		&& satellite_vehicle_mode_capacity_feasibility == true
		&& satellite_freight_capacity_feasibility == true) {
		std::cout << "First-tier solution is feasible " << std::endl;
		return true;
	}
	else {
		std::cout << "Error: First-tier solution is infeasible " << std::endl;
		std::cout << "Demand_assignment: " << demand_assignment << std::endl;
		std::cout << "Fleet size: " << fleet_size_capacity_feasibility << std::endl;
		std::cout << "satellite capacity: " << satellite_vehicle_capacity_feasibility << std::endl;
		std::cout << "cooperations intensity: " << cooperation_intensity << std::endl;
		std::cout << "Satellite vehicle mode feasibility: " << satellite_vehicle_mode_capacity_feasibility << std::endl;
		std::cout << "Satellite freight capacity feasibility: " << satellite_freight_capacity_feasibility << std::endl;
		return false;
	}



	
}

bool check_second_tier_feasibility(Instance my_instance, Solution my_solution, double alpha) {


	// Map demand to arrival date
	
	std::map<int, int> demand_arrivalperiod_mapping;
	// Assignment
	//std::cout << "Check if every demand is assigned exactly once" << std::endl;
	bool assignment_feasibility = true;
	for (auto& demand : my_instance.D) {
		int sum = 0;
		for (auto& sat : my_instance.Z) {
			for (int route_id = 0; route_id < my_solution.routes_per_satellite[sat].size(); route_id++) {

				for (int demand_id = 0; demand_id < my_solution.routes_per_satellite[sat][route_id].size(); demand_id++) {

					if (my_solution.routes_per_satellite[sat][route_id][demand_id] == demand) {
						//std::cout << "Demand " << demand << " is assgined" << std::endl; 
						sum = sum + 1;

						// Save the arrival date
						demand_arrivalperiod_mapping[demand] = my_solution.arrival_time_sat_route_id[sat][route_id][demand_id];
					}
				}
			}
		}
		if (sum != 1) {
			assignment_feasibility = false;
			std::cout << "Infeasable: Check for error" << std::endl;
		}
	}
	 
	// Due dates
	//std::cout << "Check due date feasibility" << std::endl;
	bool due_date_feasibility = true;
	for (auto& demand : my_instance.D) {
		if (demand_arrivalperiod_mapping[demand] > my_instance.b_d[demand]) {
			due_date_feasibility = false;
			std::cout << "Demand " << demand << " Arrival: " << demand_arrivalperiod_mapping[demand] << " due date: " << my_instance.b_d[demand] << std::endl;
		}
	}

	// Release dates
	//std::cout << "Check release date feasibility" << std::endl;
	bool release_date_feasibility = true;

	std::map<int, int> demand_release_date_mapping;
	
	for (auto& demand : my_instance.D) {
		for (auto& sat : my_instance.Z) {
			for (auto& service : my_instance.R) {
				if (my_solution.x_d_z_r[demand][sat][service] == true) {
					demand_release_date_mapping[demand] = my_instance.Pi_r_z[service][sat];			
				}
			}
		}
	}

	std::map<int, int> demand_departure_mapping;

	for (auto& demand : my_instance.D) {
		for (int satellite_id = 0; satellite_id < my_solution.routes_per_satellite.size(); satellite_id++) {
			for (int route_id = 0; route_id < my_solution.routes_per_satellite[satellite_id].size(); route_id++) {
				for (auto& inner_demand : my_solution.routes_per_satellite[satellite_id][route_id]) {
					if (inner_demand == demand) {
						//std::cout << "Departure date for demand " << demand << " is " << my_solution.start_time_sat_route[satellite_id][route_id] << std::endl;
						demand_departure_mapping[demand] = my_solution.start_time_sat_route[satellite_id][route_id];
					}
				}

			}
		}
	}

	for (auto& demand : my_instance.D) {
		//std::cout << "Demand: " << demand << "Release: " << demand_release_date_mapping[demand] << " Departure : " << demand_departure_mapping[demand] << std::endl;
		if (demand_release_date_mapping[demand] > demand_departure_mapping[demand]) {
			std::cout << "Demand: " << demand << "Release: " << demand_release_date_mapping[demand] << " Departure : " << demand_departure_mapping[demand] << std::endl;
			release_date_feasibility = false;
		}
	}

	// Wichtig: Capacity noch von Instanz einlesen


	// Capacity 
	//std::cout << "Check capacity feasibility" << std::endl;
	bool capacity_feasibility = true;

	for (auto& sat : my_instance.Z) {
		for (auto& route : my_solution.routes_per_satellite[sat]) {
			int used_capacity = 0;
			for (auto& demand : route) {
				used_capacity = used_capacity + my_instance.v_d[demand];
			}
			if (used_capacity > 20) {
				capacity_feasibility = false;
				std::cout << "Used capacit: " << used_capacity << " allowed " << 20 << std::endl;
			}
		}
	}



	// Time flow
	//std::cout << "Check time flow feasibility" << std::endl;
	bool time_flow_feasibility = true;
	for (auto& sat : my_instance.Z) {
		for (int route_id = 0; route_id < my_solution.routes_per_satellite[sat].size(); route_id++) {
			int current_period = my_solution.start_time_sat_route[sat][route_id];
			for (int demand_id = 0; demand_id < my_solution.routes_per_satellite[sat][route_id].size(); demand_id++) {

				if (demand_id == 0) {
					int arrival_period = my_solution.arrival_time_sat_route_id[sat][route_id][demand_id];

					int lower_bound_arrival = current_period + my_instance.p_z_d[sat][my_solution.routes_per_satellite[sat][route_id][demand_id]];
					current_period = my_solution.arrival_time_sat_route_id[sat][route_id][demand_id];

					if (arrival_period < lower_bound_arrival) {
						time_flow_feasibility == false;
					}
				}
				else {
					int arrival_period = my_solution.arrival_time_sat_route_id[sat][route_id][demand_id];

					int lower_bound_arrival = current_period + my_instance.p_z_d[sat][my_solution.routes_per_satellite[sat][route_id][demand_id]];

					current_period = my_solution.arrival_time_sat_route_id[sat][route_id][demand_id];

					if (arrival_period < lower_bound_arrival) {
						time_flow_feasibility == false;
					}

				}
			}

		}
	}


	// Check cooperation intensity feasibility
	bool cooperation_intensity_feasibility = true;
	std::vector<double>  lsp_allowed_demand_volume(my_instance.N.size());

	std::vector<int> lsp_per_demand(my_instance.D.size());



	for (auto& lsp : my_instance.N) {
		int total_demand_volume = 0;
		for (auto& demand : my_instance.D_n[lsp]) {
			total_demand_volume = total_demand_volume + my_instance.v_d[demand];
		}
		lsp_allowed_demand_volume[lsp] = (1 - alpha) * total_demand_volume;

		//std::cout << "Allowed demand volume for other lsps at lsp:" << lsp << " is " << (1 - alpha) * total_demand_volume << std::endl;
	}

	for (auto& lsp : my_instance.N) {
		for (auto& demand : my_instance.D_n[lsp]) {
			for (auto& satellite : my_instance.Z){
				for (int route_id = 0; route_id < my_solution.routes_per_satellite[satellite].size(); route_id++) {
					for (int demand_id = 0; demand_id < my_solution.routes_per_satellite[satellite][route_id].size(); demand_id++) {
						if (demand == my_solution.routes_per_satellite[satellite][route_id][demand_id] && my_solution.lsp_per_sat_route[satellite][route_id] != lsp) {
							lsp_allowed_demand_volume[lsp] = lsp_allowed_demand_volume[lsp] - my_instance.v_d[demand];
						}
					}
				}
			}
		}
		if (lsp_allowed_demand_volume[lsp] < 0) {
			cooperation_intensity_feasibility = false;
		}
		
		//std::cout << "LSP: " << lsp << " Residualvolume: " << lsp_allowed_demand_volume[lsp] << std::endl;
	}






	if (assignment_feasibility == true &&
		cooperation_intensity_feasibility == true &&
		due_date_feasibility == true &&
		release_date_feasibility == true &&
		capacity_feasibility == true &&
		time_flow_feasibility == true
		) {
		//std::cout << "Second-tier solution is feasible" << std::endl;
		return true;

	}
	else {
		std::cout << "Error: Second-tier solution is infeasible" << std::endl;
		std::cout << "assignment_feasi:" << assignment_feasibility << std::endl;
		std::cout << "cooperation_intensity_feasibility" << cooperation_intensity_feasibility << std::endl;
		std::cout << "due_date_feasibility" << due_date_feasibility << std::endl;
		std::cout << "release_date_feasibility" << release_date_feasibility << std::endl;
		std::cout << "capacity_feasibility" << capacity_feasibility << std::endl;
		std::cout << "time_flow_feasibility:" << time_flow_feasibility << std::endl;
		return false;
	}

}


bool check_connection_feasibility(Instance my_instance, Solution my_solution) {

	bool connection_feasibility = false;
	// Satellite assignment
	bool satellite_feasibility = true;

	std::vector<int> satellite_per_demand_first;
	satellite_per_demand_first.resize(my_instance.D.size());

	std::vector<int> satellite_per_demand_second;
	satellite_per_demand_second.resize(my_instance.D.size());

	for (auto& demand : my_instance.D) {
		for (auto& satellite : my_instance.Z) {
			
			// Check first-tier satellite
			int assignment_sum = 0;

			for (auto& service : my_instance.R) {
				assignment_sum = assignment_sum + my_solution.x_d_z_r[demand][satellite][service];
			}

			if (assignment_sum == 1) {
				satellite_per_demand_first[demand] = satellite;
			}


			// Check second-tier
			for (int route_id = 0; route_id < my_solution.routes_per_satellite[satellite].size(); route_id++) {

				for (int demand_id = 0; demand_id < my_solution.routes_per_satellite[satellite][route_id].size(); demand_id++) {
					if (my_solution.routes_per_satellite[satellite][route_id][demand_id] == demand) {
						satellite_per_demand_second[demand] = satellite;
					}
				}
			}
		}

		//std::cout << "Demand: " << demand << " Satellite first: " << satellite_per_demand_first[demand] << " Satellite second " << satellite_per_demand_second[demand] << std::endl;
		if (satellite_per_demand_first[demand] != satellite_per_demand_second[demand]) {
			satellite_feasibility = false;
			std::cout << " Error in Satellite feasibility" << std::endl;
		}
	}

	
	// Fullfillment must be before due date
	bool time_feasibility = true;

	std::vector<int> arrival_first;
	arrival_first.resize(my_instance.D.size());

	std::vector<int> departure_second;
	departure_second.resize(my_instance.D.size());

	for (auto& demand : my_instance.D) {

		int arrival = 0;
		for (auto& satellite : my_instance.Z) {
			for (auto& service : my_instance.R) {
				arrival = arrival + my_instance.Pi_r_z[service][satellite] * my_solution.x_d_z_r[demand][satellite][service];

			}
		}
		//std::cout << "Demand: " << demand << " arrival: " << arrival << std::endl;

		int departure;
		for (auto& satellite : my_instance.Z) {
			for (int route_id = 0; route_id < my_solution.routes_per_satellite[satellite].size(); route_id++) {

				for (int demand_id = 0; demand_id < my_solution.routes_per_satellite[satellite][route_id].size(); demand_id++) {
					if (my_solution.routes_per_satellite[satellite][route_id][demand_id] == demand) {
						departure = my_solution.arrival_time_sat_route_id[satellite][route_id][demand_id];
					}
				}
			}
		}
		//std::cout << "Demand: " << demand << " departure: " << departure << std::endl;

		if (arrival > departure) {
			time_feasibility = false;
			std::cout << " Error Time feasibility " << std::endl;
		}
	}

	if (satellite_feasibility == true &&
		time_feasibility == true ) {
		std::cout << "Connection is feasible" << std::endl;
		connection_feasibility = true;
	}
	else {
		std::cout << "Connection is not feasible" << std::endl;
		connection_feasibility = false;
	}

	return connection_feasibility;
	
}