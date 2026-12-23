#include "feedback.hpp"
#include <cassert>
#include <stdexcept>
int main(){
 std::vector<feedback::Topic> topics;
 topics.push_back(feedback::Topic{"billing",{"refund","invoice"}});
 topics.push_back(feedback::Topic{"delivery",{"late","courier"}});
 std::vector<std::string> comments={"Need a REFUND","Courier was late","General praise"};
 feedback::Result r=feedback::cluster(comments,topics);
 assert(r.topic_indices[0].size()==1 && r.topic_indices[0][0]==0);
 assert(r.topic_indices[1].size()==1 && r.topic_indices[1][0]==1);
 assert(r.unmatched.size()==1 && r.unmatched[0]==2);
 bool threw=false; try{feedback::cluster(comments,std::vector<feedback::Topic>(1,feedback::Topic{"x",{""}}));}catch(const std::invalid_argument&){threw=true;} assert(threw);
}
