#include <iostream>
#include "Structures.h"





// First-tier costs
double evaluat_first_tier_costs(Solution& my_solution, Instance& my_instance, bool second_tier_routing_approximation) {
    
    double first_tier_costs = 0;

    // Service operating costs
    for (auto& service : my_instance.R) {
        first_tier_costs = first_tier_costs + my_solution.y_r[service] * my_instance.k_r[service];
    }

    // Demand to 
    for (auto& demand : my_instance.D) {
        for (auto& satellite : my_instance.Z) {
            for (auto& service : my_instance.R) {
                first_tier_costs = first_tier_costs + my_solution.x_d_z_r[demand][satellite][service] * my_instance.f_d_e[demand][my_instance.e_r[service]];
            }
        }
    }

    // Demand to 
    if (second_tier_routing_approximation == true) {
        for (auto& demand : my_instance.D) {
            for (auto& satellite : my_instance.Z) {
                for (auto& service : my_instance.R) {
                    first_tier_costs = first_tier_costs + my_solution.x_d_z_r[demand][satellite][service] * my_instance.c_z_d[satellite][demand];
                }
            }
        }
    }

    // approximated_second-tier-routing
    
    //std::cout << "First-tier costs are " << first_tier_costs << std::endl;

    return first_tier_costs;
}

// Second-tier costs
double evaluat_second_tier_costs(Solution my_solution, Instance my_instance) {

	double total_costs = 0;
	for (auto& satellite : my_instance.Z) {
		//std::cout << "Satellite " << satellite << std::endl;
		int route_index = 0;
		for (auto& route : my_solution.routes_per_satellite[satellite]) {
			//std::cout << "Route: " << route_index << std::endl;
			//std::cout << "Starting Period" << my_solution.start_time_sat_route[satellite][route_index] << std::endl;
			//std::cout << "Assigned demands" << std::endl;
			if (route.size() == 1) {

				total_costs = total_costs + 2 * my_instance.c_z_d[satellite][route[0]];
			}
			else {
				int demand_index = 0;
				for (auto& demand : route) {
					//std::cout << "Demand" << demand << " with arrival period=" << my_solution.arrival_time_sat_route_id[satellite][route_index][demand_index] << " and and due date:" << my_instance.b_d[demand] << " and release date at satellite " << release_dates[demand] << std::endl;
					if (demand_index == 0) {
						total_costs = total_costs + my_instance.c_z_d[satellite][demand];
						demand_index++;
					}
					else if (demand_index == route.size() - 1) {
						total_costs = total_costs + my_instance.c_i_j[route[demand_index - 1]][demand] + my_instance.c_z_d[satellite][demand];
						demand_index++;
					}
					else {
						total_costs = total_costs + my_instance.c_i_j[route[demand_index - 1]][demand];
						demand_index++;
					}
				}

			}
			route_index++;
		}
	}

	//std::cout << "Total second-tier costs: " << total_costs << std::endl;

	return total_costs;


}




// First-tier costs
double evaluat_service_operating_cost(Solution my_solution, Instance my_instance) {

    double service_operating_costs = 0;

    // Service operating costs
    for (auto& service : my_instance.R) {
        service_operating_costs = service_operating_costs + my_solution.y_r[service] * my_instance.k_r[service];
    }


    // approximated_second-tier-routing

    //std::cout << "First-tier costs are " << first_tier_costs << std::endl;

    return service_operating_costs;
}
