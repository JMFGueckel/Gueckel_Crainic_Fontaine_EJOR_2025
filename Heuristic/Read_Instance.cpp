#include <iostream>
#include <fstream>
#include <nlohmann/json.hpp>
#include <vector>
#include <dirent.h>
#include "Structures.h"


// Wichtig: cij und pij  sind noch nicht eingelsen. Dafür muss noh eine Lösung gefunden werden

using json = nlohmann::json;

void read_json_instance(const std::string& file_path, Instance& instance) {




    // Filenames of the Sets
    std::string D_file = file_path + "/D.json";
    std::string Z_file = file_path + "/Z.json";
    std::string T_file = file_path + "/T.json";
    std::string M_file = file_path + "/M.json";
    std::string R_file = file_path + "/R.json";
    std::string E_file = file_path + "/E.json";
    std::string K_file = file_path + "/K.json";
    std::string N_file = file_path + "/N.json";
    std::string P_file = file_path + "/P.json";


    // Parse the D JSON file
    std::ifstream D_stream(D_file);
    nlohmann::json D_root;
    D_stream >> D_root;

    int D_index = 0;
    for (const auto& element : D_root) {
        instance.D.push_back(D_index);
        instance.D_string_map[element] = D_index;
        instance.D_int_map[D_index] = element;
        D_index++;
    }
    std::cout << "D succesfully loaded" << std::endl;


    // Parse the Z JSON file
    std::ifstream Z_stream(Z_file);
    nlohmann::json Z_root;
    Z_stream >> Z_root;

    int Z_index = 0;
    for (const auto& element : Z_root) {
        instance.Z.push_back(Z_index);
        instance.Z_string_map[element] = Z_index;
        instance.Z_int_map[Z_index] = element;
        Z_index++;
    }
    std::cout << "Z succesfully loaded" << std::endl;


    // Parse the T JSON file
    std::ifstream T_stream(T_file);
    nlohmann::json T_root;
    T_stream >> T_root;

    int T_index = 0;
    for (const auto& element : T_root) {
        instance.T.push_back(T_index);
        instance.T_string_map[element] = T_index;
        instance.T_int_map[T_index] = element;
        T_index++;
    }
    std::cout << "T succesfully loaded" << std::endl;


    // Parse the M JSON file
    std::ifstream M_stream(M_file);
    nlohmann::json M_root;
    M_stream >> M_root;

    int M_index = 0;
    for (const auto& element : M_root) {
        instance.M.push_back(M_index);
        instance.M_string_map[element] = M_index;
        instance.M_int_map[M_index] = element;
        M_index++;
    }
    std::cout << "M succesfully loaded" << std::endl;


    // Parse the E JSON file
    std::ifstream E_stream(E_file);
    nlohmann::json E_root;
    E_stream >> E_root;

    int E_index = 0;
    for (const auto& element : E_root) {
        instance.E.push_back(E_index);
        instance.E_string_map[element] = E_index;
        instance.E_int_map[E_index] = element;
        E_index++;
    }
    std::cout << "E succesfully loaded" << std::endl;


    // Parse the R JSON file
    std::ifstream R_stream(R_file);
    nlohmann::json R_root;
    R_stream >> R_root;


    for (const auto& element : R_root) {
        instance.R.push_back(element);
    }
    std::cout << "R succesfully loaded" << std::endl;

    // Parse the K JSON file
    std::ifstream K_stream(K_file);
    nlohmann::json K_root;
    K_stream >> K_root;


    for (const auto& element : K_root) {
        instance.K.push_back(element);
    }
    std::cout << "K succesfully loaded" << std::endl;

    // Parse the N JSON file
    std::ifstream N_stream(N_file);
    nlohmann::json N_root;
    N_stream >> N_root;


    for (const auto& element : N_root) {
        instance.N.push_back(element);
    }
    std::cout << "N succesfully loaded" << std::endl;

    // Parse the P JSON file
    std::ifstream P_stream(P_file);
    nlohmann::json P_root;
    P_stream >> P_root;


    for (const auto& element : P_root) {
        instance.P.push_back(element);
    }

    std::cout << "P succesfully loaded" << std::endl;


    std::string D_n_file = file_path + "/D_n.json";
    std::string K_n_file = file_path + "/K_n.json";
    std::string K_z_file = file_path + "/K_z.json";
    std::string R_n_file = file_path + "/R_n.json";
    std::string T_m_file = file_path + "/T_m.json";
    std::string Z_r_file = file_path + "/Z_r.json";

    //D_n
    std::ifstream D_n_stream(D_n_file);
    nlohmann::json D_n_root;
    D_n_stream >> D_n_root;
    for (json::iterator it = D_n_root.begin(); it != D_n_root.end(); ++it) {

        std::vector<std::string> D_string_value = it.value();
        std::vector<int> D_int_values;

        for (const auto& demand : D_string_value) {
            D_int_values.push_back(instance.D_string_map[demand]); 
        }
        // initialize a vector with specific length
        int length = D_int_values.size();
        instance.D_n.resize(length);
        instance.D_n[std::stoi(it.key())] = D_int_values;

    }

    std::cout << "D_n succesfully loaded" << std::endl;

    //K_n
    std::ifstream K_n_stream(K_n_file);
    nlohmann::json K_n_root;
    K_n_stream >> K_n_root;
    for (json::iterator it = K_n_root.begin(); it != K_n_root.end(); ++it) {

        std::vector<int> K_int_value = it.value();

        int length = K_int_value.size();
        instance.K_n.resize(length);
        instance.K_n[stoi(it.key())] = K_int_value;

    }
    std::cout << "K_n succesfully loaded" << std::endl;

    //Z_r
    std::ifstream Z_r_stream(Z_r_file);
    nlohmann::json Z_r_root;
    Z_r_stream >> Z_r_root;
    instance.Z_r.resize(instance.R.size());

    for (json::iterator it = Z_r_root.begin(); it != Z_r_root.end(); ++it) {

        
        std::vector<std::string> Z_string_value = it.value();
        std::vector<int> Z_int_values;
        //std::cout << " Bis hierher ok " << std::endl;
        //std::cout << std::stoi(it.key()) << std::endl;

        for (const auto& satellite : Z_string_value) {
            Z_int_values.push_back(instance.Z_string_map[satellite]);
        }
        instance.Z_r[std::stoi(it.key())] = Z_int_values;

    }
    std::cout << "Z_r succesfully loaded" << std::endl;

    //K_z
    std::ifstream K_z_stream(K_z_file);
    nlohmann::json K_z_root;
    K_z_stream >> K_z_root;
    instance.K_z.resize(instance.Z.size());
    for (json::iterator it = K_z_root.begin(); it != K_z_root.end(); ++it) {

        std::cout << "K_z loop starts succesfully loaded" << std::endl;

        std::vector<int> K_int_value = it.value();

        std::cout << "K_z loop1" << std::endl;

        int length = K_int_value.size();

        std::cout << "K_z loop2" << std::endl;
        instance.K_z.resize(length);

        std::cout << "K_z loop3" << std::endl;

        std::cout << it.key() << std::endl;

        for (int i = 0; i < K_int_value.size(); ++i) {
            
            std::cout << K_int_value[i];
        }

        instance.K_z[instance.Z_string_map[it.key()]] = K_int_value;

        std::cout << "K_z loop4" << std::endl;

    }

    std::cout << "K_z succesfully loaded" << std::endl;
    //R_n
    std::ifstream R_n_stream(R_n_file);
    nlohmann::json R_n_root;
    R_n_stream >> R_n_root;
    for (json::iterator it = R_n_root.begin(); it != R_n_root.end(); ++it) {

        std::vector<int> R_int_value = it.value();

        std::cout << "Bis hierin ok" << std::endl;
        int length = R_int_value.size();

        std::cout << "Bis hierin ok. Length: "<< length << std::endl;
        instance.R_n.resize(length);

        std::cout << "Bis hierin ok2" << std::endl;
        instance.R_n[std::stoi(it.key())] = R_int_value;
        std::cout << "Bis hierin ok3" << std::endl;
    }
    std::cout << "R_n succesfully loaded" << std::endl;

    //T_m
    std::ifstream T_m_stream(T_m_file);
    nlohmann::json T_m_root;
    T_m_stream >> T_m_root;
    instance.T_m.resize(T_m_root.size());
    for (json::iterator it = T_m_root.begin(); it != T_m_root.end(); ++it) {

        std::vector<std::string> T_str_value = it.value();
        std::vector<int> T_int_value;

        T_int_value.resize(it.value().size());

        for (int i = 0; i < T_int_value.size(); i++) {
            T_int_value[i] = instance.T_string_map[T_str_value[i]];
        }

        instance.T_m[instance.M_string_map[it.key()]] = T_int_value;
    }
    std::cout << "T_m succesfully loaded" << std::endl;

    std::string R_d_z_file = file_path + "/R_d_z.json";
    std::string R_p_z_file = file_path + "/R_p_z.json";


    // R_d_z
    std::ifstream R_d_z_stream(R_d_z_file);
    nlohmann::json R_d_z_root;
    R_d_z_stream >> R_d_z_root;
    instance.R_d_z.resize(R_d_z_root.size());
    for (nlohmann::json::iterator it = R_d_z_root.begin(); it != R_d_z_root.end(); ++it) {

        // get string as well as int for d
        std::string d = it.key();

        int d_int = instance.D_string_map[d];
        nlohmann::json d_map = it.value();

        // size the subvector
        instance.R_d_z[d_int].resize(d_map.size());

        for (nlohmann::json::iterator inner_it = d_map.begin(); inner_it != d_map.end(); ++inner_it) {
            std::string z = inner_it.key();
            int z_int = instance.Z_string_map[z];
            nlohmann::json z_map = inner_it.value();
            // resize the subvector
            instance.R_d_z[d_int][z_int].resize(z_map.size());

            // insert the vector of Services
            std::vector<int> r_vector = R_d_z_root[d][z];

            // insert in instance
            instance.R_d_z[d_int][z_int] = r_vector;

        }
    }
    std::cout << "R_d_z succesfully loaded" << std::endl;

    // R_p_z
    std::ifstream R_p_z_stream(R_p_z_file);
    nlohmann::json R_p_z_root;
    R_p_z_stream >> R_p_z_root;
    instance.R_p_z.resize(R_p_z_root.size());

    for (nlohmann::json::iterator it = R_p_z_root.begin(); it != R_p_z_root.end(); ++it) {

        // get string as well as int for d
        std::string p = it.key();

        int p_int = std::stoi(p);

        nlohmann::json p_map = it.value();

        // size the subvector
        instance.R_p_z[p_int].resize(p_map.size());

        for (nlohmann::json::iterator inner_it = p_map.begin(); inner_it != p_map.end(); ++inner_it) {
            std::string z = inner_it.key();
            int z_int = instance.Z_string_map[z];
            nlohmann::json z_map = inner_it.value();
            // resize the subvector
            instance.R_p_z[p_int][z_int].resize(z_map.size());

            // insert the vector of Services
            std::vector<int> r_vector = R_p_z_root[p][z];

            // insert in instance
            instance.R_p_z[p_int][z_int] = r_vector;

        }
    }

    std::cout << "R_p_z succesfully loaded" << std::endl;
    // Filenames
    std::string R_p_e_t_file = file_path + "/R_p_e_t.json";
    std::string R_p_z_m_file = file_path + "/R_p_z_m.json";

    // R_p_z_m
    std::ifstream R_p_z_m_stream(R_p_z_m_file);
    nlohmann::json R_p_z_m_root;
    R_p_z_m_stream >> R_p_z_m_root;
    instance.R_p_z_m.resize(R_p_z_m_root.size());

    for (nlohmann::json::iterator it = R_p_z_m_root.begin(); it != R_p_z_m_root.end(); ++it) {

        // get string as well as int for d
        std::string p = it.key();

        int p_int = std::stoi(p);

        nlohmann::json p_map = it.value();

        // size the subvector
        instance.R_p_z_m[p_int].resize(p_map.size());

        for (nlohmann::json::iterator inner_it = p_map.begin(); inner_it != p_map.end(); ++inner_it) {

            std::string z = inner_it.key();
            int z_int = instance.Z_string_map[z];

            nlohmann::json z_map = inner_it.value();

            // resize the subvector
            instance.R_p_z_m[p_int][z_int].resize(z_map.size());
            

            for (nlohmann::json::iterator inner2_it = z_map.begin(); inner2_it != z_map.end(); ++inner2_it) {
                std::string m = inner2_it.key();
                int m_int = instance.M_string_map[m];

                nlohmann::json m_map = inner2_it.value();
                // resize the subvector
                instance.R_p_z_m[p_int][z_int][m_int].resize(m_map.size());

                // insert the vector of Services
                std::vector<int> r_vector = R_p_z_m_root[p][z][m];

                // insert in instance
                instance.R_p_z_m[p_int][z_int][m_int] = r_vector;

                // insert in instance
                instance.R_p_z_m[p_int][z_int][m_int] = r_vector;

            }
        }
    }
    std::cout << "R_p_z_m succesfully loaded" << std::endl;
    // R_p_e_t
    std::ifstream R_p_e_t_stream(R_p_e_t_file);
    nlohmann::json R_p_e_t_root;
    R_p_e_t_stream >> R_p_e_t_root;
    instance.R_p_e_t.resize(R_p_e_t_root.size());

    for (nlohmann::json::iterator it = R_p_e_t_root.begin(); it != R_p_e_t_root.end(); ++it) {

        // get string as well as int for d
        std::string p = it.key();

        int p_int = std::stoi(p);

        nlohmann::json p_map = it.value();

        // size the subvector
        instance.R_p_e_t[p_int].resize(p_map.size());


        for (nlohmann::json::iterator inner_it = p_map.begin(); inner_it != p_map.end(); ++inner_it) {

            std::string e = inner_it.key();
            int e_int = instance.E_string_map[e];

            nlohmann::json e_map = inner_it.value();

            // resize the subvector
            //std::cout << "Resize with " << e_map.size() << std::endl;
            instance.R_p_e_t[p_int][e_int].resize(e_map.size());

            for (nlohmann::json::iterator inner2_it = e_map.begin(); inner2_it != e_map.end(); ++inner2_it) {
                std::string t = inner2_it.key();
                int t_int = instance.T_string_map[t];

                nlohmann::json t_map = inner2_it.value();
                // resize the subvector
                instance.R_p_e_t[p_int][e_int][t_int].resize(t_map.size());

                // insert the vector of Services
                std::vector<int> r_vector = R_p_e_t_root[p][e][t];

                // insert in instance
                instance.R_p_e_t[p_int][e_int][t_int] = r_vector;

            }

        }

    }
    std::cout << "R_p_e_t succesfully loaded" << std::endl;

    // Read in parameters with one dimension
    std::string b_d_file = file_path + "/b_d.json";
    std::string ba_d_file = file_path + "/ba_d.json";
    std::string e_r_file = file_path + "/e_r.json";
    std::string k_r_file = file_path + "/k_r.json";
    std::string t_r_file = file_path + "/t_r.json";
    std::string u_t_file = file_path + "/u_t.json";
    std::string v_d_file = file_path + "/v_d.json";
    std::string z_k_start_file = file_path + "/z_k_start.json";
    std::string z_k_end_file = file_path + "/z_k_end.json";
    std::string start_r_file = file_path + "/start_r.json";
    std::string end_r_file = file_path + "/end_r.json";


    // b_d
    std::ifstream b_d_stream(b_d_file);
    nlohmann::json b_d_root;
    b_d_stream >> b_d_root;

    //resize
    instance.b_d.resize(b_d_root.size());
    for (json::iterator it = b_d_root.begin(); it != b_d_root.end(); ++it) {

        instance.b_d[instance.D_string_map[it.key()]] = it.value();

    }

    // ba_d
    std::ifstream ba_d_stream(ba_d_file);
    nlohmann::json ba_d_root;
    ba_d_stream >> ba_d_root;

    //resize
    instance.ba_d.resize(ba_d_root.size());
    for (json::iterator it = ba_d_root.begin(); it != ba_d_root.end(); ++it) {

        instance.ba_d[instance.D_string_map[it.key()]] = it.value();

    }

    // v_d
    std::ifstream v_d_stream(v_d_file);
    nlohmann::json v_d_root;
    v_d_stream >> v_d_root;

    //resize
    instance.v_d.resize(v_d_root.size());
    for (json::iterator it = v_d_root.begin(); it != v_d_root.end(); ++it) {

        instance.v_d[instance.D_string_map[it.key()]] = it.value();

    }


    // e_r
    std::ifstream e_r_stream(e_r_file);
    nlohmann::json e_r_root;
    e_r_stream >> e_r_root;
    instance.e_r.resize(e_r_root.size());

    for (json::iterator it = e_r_root.begin(); it != e_r_root.end(); ++it) {

        instance.e_r[std::stoi(it.key())] = instance.E_string_map[it.value()];

    }

    // k_r
    std::ifstream k_r_stream(k_r_file);
    nlohmann::json k_r_root;
    k_r_stream >> k_r_root;
    instance.k_r.resize(k_r_root.size());

    for (json::iterator it = k_r_root.begin(); it != k_r_root.end(); ++it) {

        instance.k_r[std::stoi(it.key())] = it.value();

    }

    // start_r
    std::ifstream start_r_stream(start_r_file);
    nlohmann::json start_r_root;
    start_r_stream >> start_r_root;
    instance.start_r.resize(start_r_root.size());

    for (json::iterator it = start_r_root.begin(); it != start_r_root.end(); ++it) {

        instance.start_r[std::stoi(it.key())] = it.value();

    }

    // end_r
    std::ifstream end_r_stream(end_r_file);
    nlohmann::json end_r_root;
    end_r_stream >> end_r_root;
    instance.end_r.resize(end_r_root.size());

    for (json::iterator it = end_r_root.begin(); it != end_r_root.end(); ++it) {

        instance.end_r[std::stoi(it.key())] = it.value();

    }


    // t_r
    std::ifstream t_r_stream(t_r_file);
    nlohmann::json t_r_root;
    t_r_stream >> t_r_root;
    instance.t_r.resize(t_r_root.size());

    for (json::iterator it = t_r_root.begin(); it != t_r_root.end(); ++it) {

        instance.t_r[std::stoi(it.key())] = instance.T_string_map[it.value()];

    }

    // u_t
    std::ifstream u_t_stream(u_t_file);
    nlohmann::json u_t_root;
    u_t_stream >> u_t_root;
    instance.u_t.resize(u_t_root.size());

    for (json::iterator it = u_t_root.begin(); it != u_t_root.end(); ++it) {

        instance.u_t[instance.T_string_map[it.key()]] = it.value();

    }

    // z_k_start
    std::ifstream z_k_start_stream(z_k_start_file);
    nlohmann::json z_k_start_root;
    z_k_start_stream >> z_k_start_root;
    instance.z_k_start.resize(z_k_start_root.size());

    //resize
    instance.z_k_start.resize(z_k_start_root.size());
    for (json::iterator it = z_k_start_root.begin(); it != z_k_start_root.end(); ++it) {

        instance.z_k_start[std::stoi(it.key())] = instance.Z_string_map[it.value()];

    }

    // z_k_end
    std::ifstream z_k_end_stream(z_k_end_file);
    nlohmann::json z_k_end_root;
    z_k_end_stream >> z_k_end_root;
    instance.z_k_end.resize(z_k_end_root.size());

    //resize
    instance.z_k_end.resize(z_k_end_root.size());
    for (json::iterator it = z_k_end_root.begin(); it != z_k_end_root.end(); ++it) {

        instance.z_k_end[std::stoi(it.key())] = instance.Z_string_map[it.value()];

    }

    // Read in parameters with one dimension -> Um cij undpij muss ich mich noch kümmern, eventuell einfach nochmal Satellites definieren mit Zahlen  größer demand

    // Filenames

    std::string a_z_p_file = file_path + "/a_z_p.json";
    std::string b_z_p_file = file_path + "/b_z_p.json";
    std::string c_i_j_file = file_path + "/c_i_j.json";
    std::string f_d_e_file = file_path + "/f_d_e.json";
    std::string n_e_t_file = file_path + "/n_e_t.json";
    std::string p_i_j_file = file_path + "/p_i_j.json";
    std::string Pi_r_z_file = file_path + "/Pi_r_z.json";


    // a_z_p
    std::ifstream a_z_p_stream(a_z_p_file);
    nlohmann::json a_z_p_root;
    a_z_p_stream >> a_z_p_root;
    //resize
    instance.a_z_p.resize(a_z_p_root.size());

    for (json::iterator it = a_z_p_root.begin(); it != a_z_p_root.end(); ++it) {

        std::string z = it.key();
        int z_int = instance.Z_string_map[z];

        nlohmann::json z_map = it.value();

        //resize
        instance.a_z_p[z_int].resize(z_map.size());
        
        for (nlohmann::json::iterator inner_it = z_map.begin(); inner_it != z_map.end(); ++inner_it) {

            // get p  
            std::string p = inner_it.key();
            int p_int = std::stoi(p);
            // get value
            nlohmann::json a = inner_it.value();
            auto a_value = a.get<int>();
            // assignvalue
            instance.a_z_p[z_int][p_int] = a_value;
        }
    }

    // b_z_p
    std::ifstream b_z_p_stream(b_z_p_file);
    nlohmann::json b_z_p_root;
    b_z_p_stream >> b_z_p_root;
    //resize
    instance.b_z_p.resize(b_z_p_root.size());

    for (json::iterator it = b_z_p_root.begin(); it != b_z_p_root.end(); ++it) {

        std::string z = it.key();
        int z_int = instance.Z_string_map[z];

        nlohmann::json z_map = it.value();

        //resize
        instance.b_z_p[z_int].resize(z_map.size());

        for (nlohmann::json::iterator inner_it = z_map.begin(); inner_it != z_map.end(); ++inner_it) {

            // get p  
            std::string p = inner_it.key();
            int p_int = std::stoi(p);
            // get value
            nlohmann::json b = inner_it.value();
            auto b_value = b.get<int>();
            // assignvalue
            instance.b_z_p[z_int][p_int] = b_value;
        }
    }

    // f_d_e
    std::ifstream f_d_e_stream(f_d_e_file);
    nlohmann::json f_d_e_root;
    f_d_e_stream >> f_d_e_root;
    //resize
    instance.f_d_e.resize(f_d_e_root.size());

    for (json::iterator it = f_d_e_root.begin(); it != f_d_e_root.end(); ++it) {

        std::string d = it.key();
        int d_int = instance.D_string_map[d];

        nlohmann::json d_map = it.value();

        //resize
        instance.f_d_e[d_int].resize(d_map.size());

        for (nlohmann::json::iterator inner_it = d_map.begin(); inner_it != d_map.end(); ++inner_it) {

            // get p  
            std::string e = inner_it.key();
            int e_int = instance.E_string_map[e];
            // get value
            nlohmann::json f = inner_it.value();
            auto f_value = f.get<int>();
            // assignvalue
            instance.f_d_e[d_int][e_int] = f_value;
        }
    }

    // n_e_t
    std::ifstream n_e_t_stream(n_e_t_file);
    nlohmann::json n_e_t_root;
    n_e_t_stream >> n_e_t_root;
    //resize
    instance.n_e_t.resize(n_e_t_root.size());

    for (json::iterator it = n_e_t_root.begin(); it != n_e_t_root.end(); ++it) {

        std::string e = it.key();
        int e_int = instance.E_string_map[e];

        nlohmann::json e_map = it.value();

        //resize
        instance.n_e_t[e_int].resize(e_map.size());

        for (nlohmann::json::iterator inner_it = e_map.begin(); inner_it != e_map.end(); ++inner_it) {

            // get p  
            std::string t = inner_it.key();
            int t_int = instance.T_string_map[t];
            // get value
            nlohmann::json n = inner_it.value();
            auto n_value = n.get<int>();
            // assignvalue
            instance.n_e_t[e_int][t_int] = n_value;
        }
    }

    // Pi_r_z
    std::ifstream Pi_r_z_stream(Pi_r_z_file);
    nlohmann::json Pi_r_z_root;
    Pi_r_z_stream >> Pi_r_z_root;
    //resize
    instance.Pi_r_z.resize(Pi_r_z_root.size());

    for (json::iterator it = Pi_r_z_root.begin(); it != Pi_r_z_root.end(); ++it) {

        std::string r = it.key();
        int r_int = std::stoi(r);

        nlohmann::json r_map = it.value();

        //resize
        instance.Pi_r_z[r_int].resize(r_map.size());

        for (nlohmann::json::iterator inner_it = r_map.begin(); inner_it != r_map.end(); ++inner_it) {

            // get p  
            std::string z = inner_it.key();
            int z_int = instance.Z_string_map[z];
            // get value
            nlohmann::json Pi = inner_it.value();
            auto Pi_value = Pi.get<int>();
            // assignvalue
            instance.Pi_r_z[r_int][z_int] = Pi_value;
        }
    }


    // c_z_d - Cost from satellite to demand
    std::ifstream c_z_d_stream(c_i_j_file);
    nlohmann::json c_z_d_root;
    c_z_d_stream >> c_z_d_root;
    //resize
    instance.c_z_d.resize(instance.Z.size());
    for (const auto& z : instance.Z) {

        instance.c_z_d[z].resize(instance.D.size());
        
        for (const auto& d : instance.D) {

            instance.c_z_d[z][d] = c_z_d_root[instance.Z_int_map[z]][instance.D_int_map[d]];
            
        }
    }

    // c_i_j - Cost from demand to demand
    std::ifstream c_i_j_stream(c_i_j_file);
    nlohmann::json c_i_j_root;
    c_i_j_stream >> c_i_j_root;
    //resize
    instance.c_i_j.resize(instance.D.size());
    for (const auto& d : instance.D) {

        instance.c_i_j[d].resize(instance.D.size());

        for (const auto& d2 : instance.D) {

            instance.c_i_j[d][d2] = c_i_j_root[instance.D_int_map[d]][instance.D_int_map[d2]];
        }
    }
 

    // p_z_d - Distance from satellite to demand
    std::ifstream p_z_d_stream(p_i_j_file);
    nlohmann::json p_z_d_root;
    p_z_d_stream >> p_z_d_root;
    //resize
    instance.p_z_d.resize(instance.Z.size());
    for (const auto& z : instance.Z) {

        instance.p_z_d[z].resize(instance.D.size());

        for (const auto& d : instance.D) {

            instance.p_z_d[z][d] = p_z_d_root[instance.Z_int_map[z]][instance.D_int_map[d]];

        }
    }

    // p_i_j - Distance from demand to demand
    std::ifstream p_i_j_stream(p_i_j_file);
    nlohmann::json p_i_j_root;
    p_i_j_stream >> p_i_j_root;
    //resize
    instance.p_i_j.resize(instance.D.size());
    for (const auto& d : instance.D) {

        instance.p_i_j[d].resize(instance.D.size());

        for (const auto& d2 : instance.D) {

            instance.p_i_j[d][d2] = p_i_j_root[instance.D_int_map[d]][instance.D_int_map[d2]];
        }
    }



    // Filename
    std::string a_z_p_m_file = file_path + "/a_z_p_m.json";

    // a_z_p_m
    std::ifstream a_z_p_m_stream(a_z_p_m_file);
    nlohmann::json a_z_p_m_root;
    a_z_p_m_stream >> a_z_p_m_root;
    //resize
    instance.a_z_p_m.resize(a_z_p_m_root.size());

    for (json::iterator it = a_z_p_m_root.begin(); it != a_z_p_m_root.end(); ++it) {

        std::string z = it.key();
        int z_int = instance.Z_string_map[z];

        nlohmann::json z_map = it.value();

        //resize
        instance.a_z_p_m[z_int].resize(z_map.size());

        for (nlohmann::json::iterator inner_it = z_map.begin(); inner_it != z_map.end(); ++inner_it) {

            // get p  
            std::string p = inner_it.key();
            int p_int = std::stoi(p);
            // get value
            nlohmann::json p_map = inner_it.value();

            // resize
            instance.a_z_p_m[z_int][p_int].resize(p_map.size());

            for (nlohmann::json::iterator inner2_it = p_map.begin(); inner2_it != p_map.end(); ++inner2_it) {

                // get m
                std::string m = inner2_it.key();
                int m_int = instance.M_string_map[m];
                // get value
                nlohmann::json a = inner2_it.value();
                auto a_value = a.get<int>();
                // assignvalue
                instance.a_z_p_m[z_int][p_int][m_int] = a_value;
            }
        }
    }

    // Second-tier servicetime
    instance.servicetime = 2;



    instance.m_r.resize(instance.R.size());

    for (auto& service : instance.R) {
        for (auto& mode : instance.M) {
            for (auto& satellite : instance.Z) {
                for (auto& period : instance.P) {
                    auto it = std::find(instance.R_p_z_m[period][satellite][mode].begin(), instance.R_p_z_m[period][satellite][mode].end(), service);

                    if (it != instance.R_p_z_m[period][satellite][mode].end()) {
                        instance.m_r[service] = mode;
                    }
                }
            }
        }
    }

}

    void print_instance_information(Instance& instance) {

        std::cout << "Number of demands: " << instance.D.size() << std::endl;

        std::cout << "Number of Services: " << instance.R.size() << std::endl;

        std::cout << "Number of LSPs: " << instance.N.size() << std::endl;

        std::cout << "Number of Satellites: " << instance.Z.size() << std::endl;

        std::cout << "Number of CDCs: " << instance.E.size() << std::endl;

    }







