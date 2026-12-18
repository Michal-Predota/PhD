#ifndef MYPARTICLE_H
#define MYPARTICLE_H

#include "TLorentzVector.h"

class myParticle
{
    TLorentzVector vec;
    int eNumber;
    int pid;
    double weight;
    public:

    TLorentzVector getTLV()const{return vec;}
    int getEventNumber()const{return eNumber;}
    int getPid()const{return pid;}
    double getWeight()const{return weight;}
    myParticle() = delete;
    myParticle(TLorentzVector tlv, int e, int id, double w) : vec(tlv), eNumber(e), pid(id), weight(w) {}
};

#endif