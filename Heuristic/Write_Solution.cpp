#include <fstream>
#include <map>
#include <iomanip>
#include "Structures.h"


void write_solution_file(std::string instance_name, std::string file_path, Solution S, Instance my_instance, int time_limit, int perturbation_without_improvement, int perturbation, int tabu_list_length, int max_nu_deleted_demands, double rand_removal_prob, double rand_insertion_prob, int max_ls_iterations, double first_tier_service_threshold, double linear_ls_threshold)
{

    // open the file
    std::ofstream file(file_path + instance_name + ".txt");

    // write the instance_name
    file << std::fixed << std::setprecision(6) << "Instance name: " << instance_name << std::endl;

    // write the objective value
    file << std::fixed << std::setprecision(6) << "Objective value: " << S.total_costs << std::endl;

    // write the instance_name
    file << std::fixed << "Solution feasible? " << std::boolalpha << S.feasibility << std::endl;

    // write the instance_name
    file << std::fixed << "Firt-tier feasible? " << std::boolalpha << S.first_tier_feasibility << std::endl;

    // write the instance_name
    file << std::fixed << "Second-tier feasible? " << std::boolalpha << S.second_tier_feasibility << std::endl;

    // write alpha1 value
    file << std::fixed << "Alpha1 " << std::boolalpha << S.alpha1 << std::endl;

    // write alpha2 value
    file << std::fixed << "Alpha2 " << std::boolalpha << S.alpha2 << std::endl;

    // write first-tier threshold
    file << std::fixed << "First-tier service threshold " <<   first_tier_service_threshold << std::endl;

    // write linear ls threshold
    file << std::fixed << "Local search threshold " << linear_ls_threshold << std::endl;


    // write time limit
    file << std::fixed << "Time limit "  << time_limit << std::endl;

    // write perturbation_without_improvement
    file << std::fixed << "Maximum number ls iterations " << max_ls_iterations << std::endl;

    // write perturbation_without_improvement
    file << std::fixed << "Maximum perturbation without improvement " << perturbation_without_improvement << std::endl;

    // Number Perturbation
    file << std::fixed << "Number perturbation " << perturbation << std::endl;

    // Tabu list length
    file << std::fixed << "Tabu list length " << tabu_list_length << std::endl;

    // Maximum number deleted demands
    file << std::fixed << "Maximum number deleted demands " << max_nu_deleted_demands << std::endl;

    // Random removal probability
    file << std::fixed << "Random removal probability " << rand_removal_prob << std::endl;

    // Rand insertion probability
    file << std::fixed << "Random insertion probability " << rand_insertion_prob << std::endl;


    // write the first tier costs
    file << std::fixed << std::setprecision(6) << "First tier costs:" << S.first_tier_costs << std::endl;

    // write the second tier costs
    file << std::fixed << std::setprecision(6) << "Second tier costs:" << S.second_tier_costs << std::endl;


    // write the computation time
    file << std::fixed << std::setprecision(6) << "Computation time: " << S.computation_time << " seconds" << std::endl;


    file << "##############  First-tier #################" << std::endl;
    file << "Active Services: " << std::endl;
    for (auto& service : my_instance.R) {
        if (S.y_r[service] == 1) {
            file << "Service " << service << " is active" << std::endl;
        }
    }

    file << "First-tier-Assignment: Demands - Service - Satellite " << std::endl;
    for (auto& demand : my_instance.D) {
        for (auto& service : my_instance.R) {
            for (auto& satellite : my_instance.Z) {
                if (S.x_d_z_r[demand][satellite][service] == 1) {
                    file << my_instance.D_int_map[demand] << " - " << service << " - " << my_instance.Z_int_map[satellite] << std::endl;
                }
            }
        }
    }

    file << "##############  Second-tier #################" << std::endl;

    int freighter_counter = 0;
    for (auto& satellite : my_instance.Z) {
        freighter_counter = freighter_counter + S.routes_per_satellite[satellite].size();
    }
    file << "Number of city freighters used: " << freighter_counter << std::endl;


    file << "Second-Tier Routing" << std::endl;

    file << "City Freighter Stations" << std::endl;
    int city_freighter_counter = 0;
    for (auto& satellite : my_instance.Z) {
        for (int route_id = 0; route_id < S.routes_per_satellite[satellite].size(); route_id++) {
            file << "city freighter " << city_freighter_counter <<  " starts in period " << S.start_time_sat_route[satellite][route_id] << std::endl;
            for (int demand_id = 0; demand_id < S.routes_per_satellite[satellite][route_id].size(); demand_id++) {
                file << "city freighter " << city_freighter_counter << " arrives in period " << S.arrival_time_sat_route_id[satellite][route_id][demand_id] << " at " << my_instance.D_int_map[S.routes_per_satellite[satellite][route_id][demand_id]] << std::endl;
            }

            city_freighter_counter++;
        }
    }


    file << "##############   Instance information #################" << std::endl;

    file << "Number of LSPs " << my_instance.N.size() << std::endl;

    file << "Number of Demands " << my_instance.D.size() << std::endl;

    for (auto& lsp : my_instance.N) {
        file << "lsp " << lsp << " has " << my_instance.D_n[lsp].size() << " demands" << std::endl;
        
    }


    file << "Number of Services " << my_instance.R.size() << std::endl;

    for (auto& lsp : my_instance.N) {
        file << "lsp " << lsp << " has " << my_instance.R_n[lsp].size() << " services" << std::endl;

    }

}

