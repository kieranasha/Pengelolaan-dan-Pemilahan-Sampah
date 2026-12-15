#include "csv_loader.hpp"
#include "linked_list.hpp"
#include "model.hpp"
#include "scoring.hpp"
#include "ranking.hpp"
#include "algorithms.hpp"
#include "validation.hpp"
#include <iomanip>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>

using namespace k03;

static std::string fmt(double v){ std::ostringstream o; o<<std::fixed<<std::setprecision(2)<<v; return o.str(); }

int main(){
    CandidateList list; std::string err;
    LoadOptions opt; opt.requireAllValid=true; opt.expectedCount=30;
    auto lr = loadCsv("data/dataset_synthetic.csv", list, opt);
    if(!lr.ok){ std::cout<<"LOAD|FAIL|"<<lr.error<<"\n"; return 1; }
    auto sr = calculateAllScores(list);
    std::cout<<"SCORE|valid="<<sr.validCount<<"|final="<<sr.finalCalculatedCount<<"|failed="<<sr.failedCount<<"\n";
    const char* ids[]={"K03-001","K03-002","K03-003","K03-004","K03-009","K03-014"};
    for(const char* id: ids){
        const Node* n=list.findNodeById(id);
        if(!n){ std::cout<<"VECTOR|"<<id<<"|NOT_FOUND\n"; continue; }
        const auto& d=n->data;
        std::cout<<"VECTOR|"<<d.id<<"|"<<fmt(d.m1)<<"|"<<fmt(d.m2)<<"|"<<fmt(d.skorAkhir)<<"|"<<statusToString(d.status)<<"\n";
    }
    std::ostringstream out;
    std::size_t ranked = buildRanking(list, out, false);
    std::cout<<"RANK_COUNT|"<<ranked<<"\n";
    int i=0; for(const Node* n=list.head(); n && i<3; n=n->next, ++i){
        std::cout<<"RANK"<<(i+1)<<"|"<<n->data.id<<"|"<<fmt(n->data.skorAkhir)<<"|"<<fmt(n->data.m1)<<"\n";
    }
    const Node* last=nullptr; for(const Node* n=list.head(); n; n=n->next) last=n;
    if(last) std::cout<<"RANK_LAST|"<<last->data.id<<"|"<<fmt(last->data.skorAkhir)<<"|"<<fmt(last->data.m1)<<"\n";

    const Node* s1 = linearSearchById(list, "K03-002");
    std::cout<<"SEARCH_ID|"<<(s1?s1->data.id:"NOT_FOUND")<<"\n";
    const Node* s2 = linearSearchById(list, "K03-999");
    std::cout<<"SEARCH_ID_MISS|"<<(s2?"FOUND":"NOT_FOUND")<<"\n";
    const Node* s3 = linearSearchByJenis(list, "B3");
    std::cout<<"SEARCH_JENIS|"<<(s3?s3->data.id:"NOT_FOUND")<<"\n";
    const Node* s4 = linearSearchByJenis(list, "XYZ");
    std::cout<<"SEARCH_JENIS_MISS|"<<(s4?"FOUND":"NOT_FOUND")<<"\n";

    // status cases
    auto mk=[&](const std::string& id,const std::string& jenis,const std::string& kont,const std::string& kar,const std::string& bah,const std::string& pot,const std::string& vol){
        RawRecord rr; rr.id=id; rr.jenisSampah=jenis; rr.kontaminasi=kont; rr.karakteristikMaterial=kar; rr.bahaya=bah; rr.potensiDaurUlang=pot; rr.volume=vol;
        auto v=classifyRecord(rr); std::cout<<"CASE|"<<id<<"|"<<statusToString(v.candidate.status)<<"|"<<v.candidate.statusReason<<"\n"; };
    mk("X1","", "10","MUDAH_TERURAI","1","10","10");
    mk("X2","SAMPAH_CAMPUR","10","MUDAH_TERURAI","1","10","10");
    mk("X3","ORGANIK","-1","MUDAH_TERURAI","1","10","10");
    mk("X4","ORGANIK","10","MUDAH_TERURAI","5","10","10");
    mk("X5","ORGANIK","10","MUDAH_TERURAI","1","","10");
    return 0;
}
