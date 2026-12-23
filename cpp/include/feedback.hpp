#pragma once
#include <algorithm>
#include <cctype>
#include <stdexcept>
#include <string>
#include <vector>
namespace feedback {
struct Topic { std::string name; std::vector<std::string> keywords; };
struct Result { std::vector<std::vector<std::size_t> > topic_indices; std::vector<std::size_t> unmatched; };
inline std::string lower_ascii(const std::string& s) {
 std::string out=s; for(std::size_t i=0;i<out.size();++i){unsigned char c=static_cast<unsigned char>(out[i]); if(c>='A'&&c<='Z') out[i]=static_cast<char>(c-'A'+'a');} return out;
}
inline Result cluster(const std::vector<std::string>& comments,const std::vector<Topic>& topics) {
 if(topics.size()>128 || comments.size()>100000) throw std::invalid_argument("input exceeds configured bounds");
 Result r; r.topic_indices.resize(topics.size());
 for(std::size_t t=0;t<topics.size();++t) {
   if(topics[t].name.empty() || topics[t].keywords.empty()) throw std::invalid_argument("topic needs name and keywords");
   for(std::size_t k=0;k<topics[t].keywords.size();++k) if(topics[t].keywords[k].empty()) throw std::invalid_argument("empty keyword");
 }
 for(std::size_t i=0;i<comments.size();++i) {
   if(comments[i].size()>8192) throw std::invalid_argument("comment too long");
   const std::string text=lower_ascii(comments[i]); bool matched=false;
   for(std::size_t t=0;t<topics.size();++t) {
     bool hit=false; for(std::size_t k=0;k<topics[t].keywords.size();++k) {
       const std::string key=lower_ascii(topics[t].keywords[k]);
       if(text.find(key)!=std::string::npos){hit=true;break;}
     }
     if(hit){r.topic_indices[t].push_back(i);matched=true;}
   }
   if(!matched) r.unmatched.push_back(i);
 }
 return r;
}
}
