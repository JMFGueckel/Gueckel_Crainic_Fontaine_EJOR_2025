#include <iostream>
#include "Structures.h"

// function 1: Two-opt for second-tier routing 
void determine_lsp_per_demand(Instance& my_instance) {

	// Determine for each demand to which LSP it belongs
	my_instance.lsp_per_demand.resize(my_instance.D.size());

	for (auto& demand : my_instance.D) {
		for (auto& lsp : my_instance.N) {
			if (std::find(my_instance.D_n[lsp].begin(), my_instance.D_n[lsp].end(), demand) != my_instance.D_n[lsp].end()) {
				my_instance.lsp_per_demand[demand] = lsp;
			}
		}
	}
}


void determine_releas_dates(Instance my_instance, Solution& my_solution) {


	// Determine for each demand the release dates out of the first-tier solution
	my_solution.release_dates.resize(my_instance.D.size());
	std::map<int, int> demand_sat_map;
	for (auto& sat : my_instance.Z) {
		for (auto& demand : my_instance.D) {
			for (auto& service : my_instance.R) {
				if (my_solution.x_d_z_r[demand][sat][service] == true) {
					//std::cout << "Demand " << demand << " Satellite " << sat << std::endl;
					my_solution.release_dates[demand] = my_instance.Pi_r_z[service][sat];
					
				}
			}
		}
	}
}





