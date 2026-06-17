// Metaheuristik.cpp : Diese Datei enthält die Funktion "main". Hier beginnt und endet die Ausführung des Programms.
//

#include <iostream>
#include <fstream>
#include <nlohmann/json.hpp>
#include <vector>
#include <dirent.h>
#include <map>
#include <string>
#include <chrono>
#include "Structures.h"

using namespace std::chrono;


// First tier heuristic to do:
// Perturbation not succesfull, wie umgehen? Bzw- wie die Anzahl geringer halten
// effizienter programmieren
// Kunden und Services randomly oder mit Logik?
// Kooperation auf zweiter Ebene

// Wochenende To do: Kooperation auch in Cycle based heuristic

int main()

{
    std::cout << "Programm starts\n";

    // Initialize instance and solution
    Instance my_instance;
    Solution my_solution;

    // Metaheuristic setting
    my_solution.alpha1 = 0;
    my_solution.alpha2 = 0;
    int time_limit = 180;
    int max_number_perturbations_without_improvement = 500; 
    int tabu_list_length = 5;
    int max_number_deleted_demands = 4;
    int max_ls_iterations = 90;
    int max_perturbations = 1000;
    double rand_removal_probability = 0.5;
    double rand_insertion_probability = 0.5;

    double first_tier_service_threshold = 1.5;
    double linear_ls_threshold = 1.1;


    //read_json_instance("C:/Users/WWA882/Documents/Wissenschaftlicher_Mitarbeiter/Forschung/Paper_1/Code/Modellierung_Gurobipy/2022_gueckelfontaine_code_ccl-1/Instances/Instance_Files", my_instance);
    read_json_instance("C:/Users/WWA882/Documents/Wissenschaftlicher_Mitarbeiter/Forschung/Paper_1/Code/Modellierung_Gurobipy/2022_gueckelfontaine_code_ccl-1/Instance_generation/Test_Instanzen_2/Instanz_2", my_instance);
    
    // Die Sachen müssen in Instanzengenerator rein
    my_instance.second_tier_capacity = 20;
    my_instance.servicetime = 2;
    my_instance.servicetime_second = 2;

    print_instance_information(my_instance);

    std::cout << "Instance succesfully loaded" << std::endl;


    // Pre calculations / initialisations
    determine_lsp_per_demand(my_instance);


    // First-tier construction
    greedy_construction_heuristic(my_instance, my_solution, 100, 1);

    // Release dates
    determine_releas_dates(my_instance, my_solution);

    // Second-tier construction
    second_tier_construction_heuristic(my_instance, my_solution, 1, 20);


    // Check feasibility
    auto first_tier_feasibility_f = check_first_tier_feasibility(my_instance, my_solution, my_solution.alpha1);

    std::cout << "Second-tier construction:" << std::boolalpha << first_tier_feasibility_f << std::endl;

    auto second_tier_feasibility_f = check_second_tier_feasibility(my_instance, my_solution, my_solution.alpha2);

    std::cout << "Second-tier construction:" << std::boolalpha << second_tier_feasibility_f << std::endl;



    double first_tier_cost = evaluat_first_tier_costs(my_solution, my_instance, false);

    std::cout << "first-tier cost before  :" << first_tier_cost << std::endl;

    double second_tier_cost = evaluat_second_tier_costs(my_solution, my_instance);
    std::cout << "second-tier cost  before :" << second_tier_cost << std::endl;

    

    auto start_time_metaheuristic= high_resolution_clock::now();
    

    integrated_cycle_based_local_search(my_instance, my_solution, max_ls_iterations, my_solution.alpha1, my_solution.alpha2, max_perturbations, tabu_list_length, max_number_deleted_demands, rand_removal_probability, rand_insertion_probability, time_limit, max_number_perturbations_without_improvement, first_tier_service_threshold, linear_ls_threshold);


    auto end_time_metaheuristic = high_resolution_clock::now();
    
    auto duration = duration_cast<seconds>(end_time_metaheuristic - start_time_metaheuristic);

    my_solution.computation_time = duration.count();



    double first_tier_cost_after = evaluat_first_tier_costs(my_solution, my_instance, false);

    std::cout << "first-tier cost after :" << first_tier_cost_after << std::endl;

    double second_tier_cost_after = evaluat_second_tier_costs(my_solution, my_instance);

    std::cout << "second-tier cost after :" << second_tier_cost_after << std::endl;

 
    auto first_tier_feasibility = check_first_tier_feasibility(my_instance, my_solution, my_solution.alpha1);

    std::cout << "First-tier feasibility:" << std::boolalpha << first_tier_feasibility << std::endl;

    auto second_tier_feasibility = check_second_tier_feasibility(my_instance, my_solution, my_solution.alpha2);

    std::cout << "Second-tier feasibility:" << std::boolalpha << second_tier_feasibility << std::endl;




    auto connection_feasibility = check_connection_feasibility(my_instance, my_solution);

    std::cout << "Connection feasibility:" << std::boolalpha << connection_feasibility << std::endl;


    my_solution.first_tier_feasibility = first_tier_feasibility;
    my_solution.second_tier_feasibility = second_tier_feasibility;

    if (my_solution.first_tier_feasibility && my_solution.second_tier_feasibility) {
        my_solution.feasibility = true;
    }


    my_solution.second_tier_costs = second_tier_cost_after;
    my_solution.first_tier_costs = first_tier_cost_after;
    my_solution.total_costs = second_tier_cost_after + first_tier_cost_after;


    write_solution_file("Heuristic_output", "C:/Users/WWA882/Documents/Wissenschaftlicher_Mitarbeiter/Forschung/Paper_1/Code/Modellierung_Gurobipy/2022_gueckelfontaine_code_ccl-1/Instance_generation/Test_Instanzen_2/Instanz_2/", my_solution, my_instance, time_limit, max_number_perturbations_without_improvement, max_perturbations, tabu_list_length, max_number_deleted_demands, rand_removal_probability, rand_insertion_probability, max_ls_iterations, first_tier_service_threshold, linear_ls_threshold);




    std::cout << " This is the ende" << std::endl;

























































    //for (auto& satellite : my_instance.Z) {

    //    for (auto& period : my_instance.P) {

    //        std::cout << " Residual for satellite " << satellite << " and period " << period << " is " << my_solution.a_z_p_residual[satellite][period] << std::endl;
    //    }
    //}

    //std::cout << " This is the end2" << std::endl;


    //for (auto& satellite : my_instance.Z) {

    //    for (auto& period : my_instance.P) {
    //        for (auto& mode : my_instance.M) {

    //            std::cout << " Residual for satellite " << satellite << " and period " << period << " and mode  " << mode << " is " << my_solution.a_z_p_residual[satellite][period] << std::endl;
    //        }
    //    }
    //}


    //// Calculate residuals
    //my_solution.a_z_p_residual.resize(my_instance.Z.size());
    //for (auto& satellite : my_instance.Z) {
    //    my_solution.a_z_p_residual[satellite].resize(my_instance.P.size());

    //    for (auto& period : my_instance.P) {

    //        // Berechne Anzahl der Services die da operieren
    //        int sum = 0;
    //        for (auto& service : my_instance.R_p_z[period][satellite]) {
    //            if (my_solution.y_r[service] == 1) {

    //                sum = sum + 1;

    //            }

    //        }

    //        my_solution.a_z_p_residual[satellite][period] = my_instance.a_z_p[satellite][period] - sum;
    //    }
    //}
    //for (auto& satellite : my_instance.Z) {

    //    for (auto& period : my_instance.P) {

    //        std::cout << " Residual for satellite " << satellite << " and period " << period << " is " << my_solution.a_z_p_residual[satellite][period] << std::endl;
    //    }
    //}


    //for (auto& satellite : my_instance.Z) {

    //    for (auto& period : my_instance.P) {

    //        std::cout << " Residual demand for satellite " << satellite << " and period " << period << " is " << my_solution.b_z_p_residual[satellite][period] << std::endl;
    //    }
    //}


    //// Calculate residuals
    //my_solution.b_z_p_residual.resize(my_instance.Z.size());
    //for (auto& satellite : my_instance.Z) {
    //    my_solution.b_z_p_residual[satellite].resize(my_instance.P.size());

    //    for (auto& period : my_instance.P) {

    //        // Berechne kummuliertes Demand volume 
    //        int sum = 0;
    //        for (auto& service : my_instance.R_p_z[period][satellite]) {
    //            for (auto& demand : my_instance.D) {
    //                if (my_solution.x_d_z_r[demand][satellite][service] == 1) {
    //                    sum = sum + my_instance.v_d[demand];
    //                }
    //            }

    //        }

    //        my_solution.b_z_p_residual[satellite][period] = my_instance.b_z_p[satellite][period] - sum;
    //    }
    //}
    //for (auto& satellite : my_instance.Z) {

    //    for (auto& period : my_instance.P) {

    //        std::cout << " Calculated B_Z_p Residual demand for satellite " << satellite << " and period " << period << " is " << my_solution.b_z_p_residual[satellite][period] << std::endl;
    //    }
    //}

    //for (auto& satellites : my_instance.Z) {
     //   std::cout << "satellite" << satellites << std::endl;
     //   for (int route_id = 0; route_id < my_solution.routes_per_satellite[satellites].size(); route_id++) {
     //       std::cout << "route " << route_id << " departs at " << my_solution.start_time_sat_route[satellites][route_id] <<  std::endl;
     //       for (int demand_id = 0; demand_id < my_solution.routes_per_satellite[satellites][route_id].size(); demand_id++) {
     //           std::cout << "demand" << my_solution.routes_per_satellite[satellites][route_id][demand_id] << " with release date: " << my_solution.release_dates[my_solution.routes_per_satellite[satellites][route_id][demand_id]] << std::endl;
     //           std::cout << "Arrival: " << my_solution.arrival_time_sat_route_id[satellites][route_id][demand_id] << std::endl;
      //      }
      //  }
    //}

    //for (auto& demand : my_instance.D) {
     //   std::cout << "Demand:" << demand << " Satellite: " << my_solution.demand_sat_route_position[demand][0] << " Route: " << my_solution.demand_sat_route_position[demand][1] << " Position:" << my_solution.demand_sat_route_position[demand][2] << std::endl;
    //}



    //delete_second_tier_demand(my_instance, my_solution, 4, my_solution.demand_sat_route_position[4][0]);

    //for (auto& demand : my_instance.D) {
     //   std::cout << "Demand:" << demand << " Satellite: " << my_solution.demand_sat_route_position[demand][0] << " Route: " << my_solution.demand_sat_route_position[demand][1] << " Position:" << my_solution.demand_sat_route_position[demand][2] << std::endl;
    //}

    //std::cout << "Demands on route" << std::endl;
    //for (auto& inner_demand : my_solution.routes_per_satellite[my_solution.demand_sat_route_position[4][0]][my_solution.demand_sat_route_position[4][1]]) {
     //   std::cout << inner_demand << std::endl;
    //}




    //auto test_vector = determine_insertion_costs(my_instance, my_solution, 4, 2, 42);
  
    //std::cout << "Cost: " << test_vector[0] << " Route: " << test_vector[1] << " Demand: " << test_vector[2] << std::endl;
    
    

    //insert_second_tier_demand(my_instance, my_solution, 4, 0, my_solution.routes_per_satellite[0].size(), 0);

    //for (auto& demand : my_instance.D) {
     //  std::cout << "Demand:" << demand << " Satellite: " << my_solution.demand_sat_route_position[demand][0] << " Route: " << my_solution.demand_sat_route_position[demand][1] << " Position:" << my_solution.demand_sat_route_position[demand][2] << std::endl;
    //}


    // Mittwoch: 
    // Kooperation bei insertion berücksichtigen
    // Cycle-based neighborhood Funktion neu schreiben
   
    // Einbettung in Produktivumgebung












    //for (auto& demand : my_instance.D) {
    //   std::cout << "Demand:" << demand << " Release Date:" << my_solution.release_dates[demand] << std::endl;
    //}

    //best_insertion_heuristic(my_instance, my_solution, 20, 600000, 0);

    
    //check_first_tier_feasibility(my_instance, my_solution,  0);

    //cycle_based_local_search(my_instance, my_solution, 100);



    //check_first_tier_feasibility(my_instance, my_solution);

    //double first_tier_cost = evaluat_first_tier_costs(my_solution, my_instance, true);

    //std::cout << "first-tier cost after construction :" << first_tier_cost << std::endl;

    //cycle_based_local_search(my_instance, my_solution, 200, 0, 100000);

    //first_tier_cost = evaluat_first_tier_costs(my_solution, my_instance, true);

    //std::cout << "first-tier cost after cycle_based :" << first_tier_cost << std::endl;

    //auto first_tier_feasibility = check_first_tier_feasibility(my_instance, my_solution, 0);

    //std::cout << "First-tier feasibility:" << std::boolalpha << first_tier_feasibility << std::endl;

    //auto connection_feasibility = check_connection_feasibility(my_instance, my_solution);

    //auto second_tier_feasibility = check_second_tier_feasibility(my_instance, my_solution, 0);


    //std::cout << std::boolalpha << first_tier_feasibility << second_tier_feasibility << connection_feasibility << std::endl;
    //for (auto& service : my_instance.R) {
     //   if (my_solution.y_r[service] == 1) {
     //       std::cout << "Service " << service << " is active " << std::endl;
     //   }
    //}


    
    
        
      // Second-tier construction heuristic
    


  

   

    

    //my_solution.first_tier_feasibility = check_first_tier_feasibility(my_instance, my_solution,  0);

    // Second-tier construction heuristic
    //second_tier_construction_heuristic(my_instance, my_solution, 0, 20);

    
    // Check connection feasibility
   

    

    //auto end_time_construction = high_resolution_clock::now();
    //auto duration = duration_cast<seconds>(end_time_construction - start_time_construction);

    //double first_tier_costs = evaluat_first_tier_costs(my_solution, my_instance, false);

    //my_solution.first_tier_costs = first_tier_costs;

   // double second_tier_costs = evaluat_second_tier_costs(my_solution, my_instance);

    //std::cout << "first-tier cost: " << first_tier_costs << " Second-tier costs: " << second_tier_costs << std::endl;
    //std::cout << " Heuristic took " << duration.count() << " seconds" << std::endl;

    //my_solution.second_tier_costs = second_tier_costs;

    //my_solution.total_costs = my_solution.first_tier_costs + my_solution.second_tier_costs;

    //std::cout << "First-tier costs: " << first_tier_costs << std::endl;

    //my_solution.first_tier_feasibility = check_first_tier_feasibility(my_instance, my_solution);

    //std::cout << "Second-tier costs " << second_tier_costs << std::endl;

    //my_solution.second_tier_feasibility = check_second_tier_feasibility(my_instance, my_solution, 0.5);

    //std::cout << "Second-tier feasibility: " << my_solution.second_tier_feasibility << std::endl;
    //my_solution.connection_feasibility = check_connection_feasibility(my_instance, my_solution);

    //if (my_solution.first_tier_feasibility == true && my_solution.second_tier_feasibility ==true && my_solution.connection_feasibility == true) {
     //   my_solution.feasibility = true;
    //}
    //else {
    //    my_solution.feasibility = false;
    //}

    //std::cout << "Final Solution feasible " << std::boolalpha <<  my_solution.feasibility << std::endl;
    // Check connection feasibility
    

    //my_solution.computation_time = duration.count();
    

    //check_second_tier_feasibility(my_instance, my_solution);
    //nearest_neighbor_construction_heuristic(my_instance, my_solution);

    // greedy_second_tier_construction


    // Second-tier 2 opt

    // first-tier cycle based

    // communication -> Here please write solutions in vector with solution values
    //communication: Second-tier should ask first-tier to deliver a certain demand 1. earlier or 2. to another satellite


}

// Gecheckt wurd: Rdz, R, Z, E
//    // Read instance
//    read_json_instance("C:/Users/WWA882/Documents/Wissenschaftlicher_Mitarbeiter/Forschung/Paper_1/Code/Modellierung_Gurobipy/2022_gueckelfontaine_code_ccl-1/Instances/Instance_Files", my_instance, 30);
//    print_instance(my_instance);
//
//
//    // Construct initial first-tier solution (If start solution is given, take start_solution)
//    std::cout << "Construction heuristic finished" << std::endl;
//    // create_initial_solution(my_instance, my_solution, iterations)
//
//
//    // Cycle-based heuristic
//    // first_tier_cycle_based_improvement(my_instance, my_solution)
//    std::cout << "First-tier cycle-based heuristic finished" << std::endl;
//
//
//    // Second_tier_construction
//    std::cout << "Second-tier-Solution is constructed" << std::endl;
//
//
//    // second_tier_2-opt(Solution(empty), Instance)
//    std::cout << "Second-tier-2-opt" << std::endl;
//
//
//
//    // How to add communication??
//    std::cout << "Communication phase starts" << std::endl;
//    
//    // Second-tier recommendations for first-tier
//    // First-tier includign recommendations
//    // Second-tier improvement
//    // Loop through it
//
//
//    // Write Solution in .txt file
//    std::cout << "Write solution in .txt file" << std::endl;
//    // print_solution(solution)
//    // write_solution_file(instance_name, file_path, solution)
//
//
//}
//
//
//
//
//
//
//
//
//
















    //std::cout << " 1. Read in json files \n" << std::endl;

    //std::string file_path = "C:/Users/WWA882/Documents/Wissenschaftlicher_Mitarbeiter/Forschung/Paper_1/Code/Modellierung_Gurobipy/2022_gueckelfontaine_code_ccl-1/Instances/Instance_Files";

    //int a = 5;

  

    //// open the directory
    //DIR* dir = opendir(file_path.c_str());

    //// check if the directory was successfully opened
    //if (dir == nullptr) {
    //    std::cout << "Error opening directory" << std::endl;
    //    return 1;
    //}

    //// define a vector to store the file names
    //std::vector<std::string> file_names;

    //// iterate over the contents of the directory
    //struct dirent* ent;
    //while ((ent = readdir(dir)) != nullptr) {

    //    // get the name of the file
    //    std::string file_name = ent->d_name;
    //    // check if the file is a json file
    //    if (file_name.find(".json") != std::string::npos) {
    //        file_names.push_back(file_name);
    //    }
    //}

    //// print the vector
    //std::cout << "List of JSON files:" << std::endl;
    //for (auto& file_name : file_names) {
    //    std::cout << " - " << file_name << std::endl;
    //}

    //// close the directory
    //closedir(dir);

    //// For each filename, create parameters
    //for (auto& file_name : file_names) {
    //    
    //}




  





    // 3. Start construction heuristic

    // First tier construction

    // Second-tier construction



    // 5. Start improvement heuristic

    // Connection between first and second-tier



    // 6. Print out the results











// Programm ausführen: STRG+F5 oder Menüeintrag "Debuggen" > "Starten ohne Debuggen starten"
// Programm debuggen: F5 oder "Debuggen" > Menü "Debuggen starten"

// Tipps für den Einstieg: 
//   1. Verwenden Sie das Projektmappen-Explorer-Fenster zum Hinzufügen/Verwalten von Dateien.
//   2. Verwenden Sie das Team Explorer-Fenster zum Herstellen einer Verbindung mit der Quellcodeverwaltung.
//   3. Verwenden Sie das Ausgabefenster, um die Buildausgabe und andere Nachrichten anzuzeigen.
//   4. Verwenden Sie das Fenster "Fehlerliste", um Fehler anzuzeigen.
//   5. Wechseln Sie zu "Projekt" > "Neues Element hinzufügen", um neue Codedateien zu erstellen, bzw. zu "Projekt" > "Vorhandenes Element hinzufügen", um dem Projekt vorhandene Codedateien hinzuzufügen.
//   6. Um dieses Projekt später erneut zu öffnen, wechseln Sie zu "Datei" > "Öffnen" > "Projekt", und wählen Sie die SLN-Datei aus.


