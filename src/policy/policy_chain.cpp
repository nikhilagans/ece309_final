// src/policy/policy_chain.cpp — YOU IMPLEMENT. Spec §5.3.

#include "policy/policy_chain.h"

#include <utility>

bool PolicyChain::add(std::unique_ptr<Policy> child) {
    if(child == nullptr){
        return false;
    }
     children_.push_back(std::move(child));

    return true;
}

std::size_t PolicyChain::size() const noexcept { return children_.size(); }

Decision PolicyChain::evaluate(const CommandRequest& req) {
    if(children_.empty()){
        return Decision::deny("Policy chain is empty", name());
    }

    Decision final_decision = Decision::allow("All policies allow", name());

    for(std::size_t i = 0; i < children_.size(); i++){
        Decision current_decision = children_[i]->evaluate(req);

        if(current_decision.kind == Decision::Kind::Deny){
            return current_decision;
        }
        if(current_decision.kind == Decision::Kind::Ask){
                if(final_decision.kind == Decision::Kind::Allow){
                    final_decision = current_decision;
                }
        }
    }
    return final_decision;
}
