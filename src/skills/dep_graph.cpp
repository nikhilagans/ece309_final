// src/skills/dep_graph.cpp — YOU IMPLEMENT. Spec §6.2.

#include "skills/dep_graph.h"
#include <algorithm>
#include <unordered_set>

bool DepGraph::add_node(const std::string& name) {
    if(has_node(name)){
        return false;
    }

    requires_[name] = std::vector<std::string>();

    return true;
}

bool DepGraph::add_edge(const std::string& from, const std::string& to) {
    if(!has_node(from)){
        return false;
    }

    for(std::size_t i = 0; i < requires_[from].size(); i++){
        if(requires_[from][i] == to){
            return false;
        }
    }

    requires_[from].push_back(to);
    required_by_[to].push_back(from);

    return true;
}

bool DepGraph::has_node(const std::string& name) const {
    if(requires_.count(name) > 0){
        return true;
    }
    else{
        return false;
    }
}

std::size_t DepGraph::node_count() const noexcept {
    return requires_.size();
}

const std::vector<std::string>& DepGraph::requirements(const std::string& name) const {
    static const std::vector<std::string> kNone;

    if(has_node(name)){
        return requires_.at(name);
    }

    return kNone;
}

bool DepGraph::order_from(const std::string& root, std::vector<std::string>* out,
                          std::string* error) const {
    if(!has_node(root)){
        *error = "unknown: " + root;
        return false;

    }

    out->clear();

    std::unordered_map<std::string, int> color;
    std::vector<std::string> path;
    return dfs(root, color, path, out, error);
}

bool DepGraph::dfs(const std::string& node,
                std::unordered_map<std::string, int>& color,
                std::vector<std::string>& path,
                std::vector<std::string>* out,
                std::string* error) const{
    color[node] = 1;
    path.push_back(node);

    for(std::size_t i = 0; i < requires_.at(node).size(); i++){

        std::string next_node = requires_.at(node)[i];

        if(!has_node(next_node)){
            *error = "missing: " + next_node + " (required by " + node + ")";     
            return false;
        }

        if(color[next_node] == 1){

            *error = "cycle: ";
            bool found = false;

            for(std::size_t j=0; j < path.size(); j++){

                if(path[j] == next_node){
                    found = true;
                }

                if(found == true){
                    *error += path[j] + " -> ";
                }
            }
            *error += next_node;
            return false;
        }

        if(color[next_node] == 0){
            if(!dfs(next_node, color, path, out, error)){
                return false;
            }
        }
    }

    color[node] = 2;
    path.pop_back();
    out->push_back(node);

    return true;
}

std::vector<std::string> DepGraph::dependents(const std::string& name) const {
    
    std::vector<std::string> result;
    std::vector<std::string> current_level;
    std::unordered_set<std::string> seen;

    current_level.push_back(name);
    seen.insert(name);

    while(!current_level.empty()){

        std::vector<std::string> next_level;

        for(std::size_t i=0; i< current_level.size(); i++){

            std::string current_node = current_level[i];

            if(required_by_.count(current_node) > 0){

                for(std::size_t j=0; j < required_by_.at(current_node).size(); j++){
                    std::string next_node = required_by_.at(current_node)[j];

                    if(seen.count(next_node) == 0){
                        seen.insert(next_node);
                        next_level.push_back(next_node);
                    }
                }
            }
        }
        std::sort(next_level.begin(), next_level.end());

        for(std::size_t i =0; i < next_level.size(); i++){
            result.push_back(next_level[i]);
        }
        current_level = next_level;
    }

    return result;
}
