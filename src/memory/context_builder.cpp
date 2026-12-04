// src/memory/context_builder.cpp — YOU IMPLEMENT. Spec §4.4.

#include "memory/context_builder.h"
#include "util/min_heap.h"

ContextPlan select_context(const std::vector<ContextItem>& items,
                           std::size_t budget, std::size_t keep_recent) {
    
    ContextPlan plan{};
    std::vector<bool> keep(items.size(), true);
    MinHeap<std::pair<int, std::size_t>>heap;

    //calculate total tokens
    plan.total_tokens = 0;

    for(std::size_t i = 0; i < items.size(); i++){
        plan.total_tokens += items[i].tokens;
    }

    //find where the messages start
    std::size_t recent_start = 0;

    if(keep_recent >= items.size()){
        recent_start = 0;
    }
    else{
        recent_start = items.size() - keep_recent;
    }

    //add messages that can be removed
    if(plan.total_tokens > budget){
        for(std::size_t i = 0; i <recent_start; i++){
            if(items[i].role != Role::System){
                if(items[i].pinned == false){
                    int rank = drop_rank(items[i].role);
                    heap.push({rank,i});
                }
            }
        }
    }

    //remove messages until it fits
    while(plan.total_tokens > budget && !heap.empty()){
        std::size_t drop_index = heap.pop().second;

        keep[drop_index] = false;
        plan.total_tokens -= items[drop_index].tokens;
    }

    //save the message indices
    for(std::size_t i = 0; i < items.size();i++){
        if(keep[i] == true){
            plan.keep.push_back(i);
        }
    }

    //check if we are over budget
    if(plan.total_tokens > budget){
        plan.over_budget = true;
    }
    else{
        plan.over_budget = false;
    }

    return plan;
}
