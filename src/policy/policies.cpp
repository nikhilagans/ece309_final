// src/policy/policies.cpp — YOU IMPLEMENT. Spec §5.2.

#include "policy/policies.h"

#include <utility>

AllowlistPolicy::AllowlistPolicy(const std::vector<std::string>& programs) {
    for(std::size_t i = 0; i < programs.size(); i++){
        programs_.insert(programs[i]);
    }
}

Decision AllowlistPolicy::evaluate(const CommandRequest& req) {
    if(programs_.count(req.program) > 0){
        return Decision::allow("Program is allowed", name());
    }
    else{
        return Decision::deny("Program is not allowed", name());
    }
}

ArgumentPatternPolicy::ArgumentPatternPolicy(std::vector<std::string> patterns)
    : patterns_(std::move(patterns)) {}

Decision ArgumentPatternPolicy::evaluate(const CommandRequest& req) {
    std::string command = req.command_line();
    for(std::size_t i=0; i < patterns_.size(); i++){
        if(patterns_[i].empty() == false){
            if(command.find(patterns_[i]) != std::string::npos){
                return Decision::deny("Unallowed pattern found", name());
            }
        }
    }
        return Decision::allow("No unallowed pattern found", name());

}

ConfirmPolicy::ConfirmPolicy(const std::vector<std::string>& programs) {
    for(std::size_t i = 0; i < programs.size(); i++){
        programs_.insert(programs[i]);
    }
}

Decision ConfirmPolicy::evaluate(const CommandRequest& req) {
    if(programs_.count(req.program) > 0){
        return Decision::ask("Program requires confirmation", name());
    } 
    else {
        return Decision::allow("Confirmation not required", name());
    }
}

RateLimitPolicy::RateLimitPolicy(std::size_t max_commands, double window_seconds, const Clock& clock)
    : max_(max_commands), window_(window_seconds), clock_(clock) {}

Decision RateLimitPolicy::evaluate(const CommandRequest& req) {
    (void)req;

    double now = clock_.now_seconds();

    //removing expired timestamps
    while(!times_.empty()){
        if(now - times_.front() >= window_){
            times_.pop();
        }
        else{
            break;
        }
    }

    //check if limit is reached
    if(times_.size() >= max_){
        return Decision::deny("Rate limit reached", name());
    }

    times_.push(now);

    
    return Decision::allow("Within rate limit", name());

}

std::size_t RateLimitPolicy::tracked() const noexcept { return times_.size(); }
