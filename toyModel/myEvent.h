#ifndef MYEVENT_H
#define MYEVENT_H

#include "myParticle.h"

class myEvent
{
    std::vector<myParticle> pions;
    int eNumber;
    double weight;
    int nParticles;
    public:
    myEvent()=delete;
    myEvent(int e, double w) : eNumber(e), weight(w) {}

    void addPion(myParticle p){pions.push_back(p);}
    std::vector<myParticle> getPions(){return pions;}
    double getWeight() {return weight;}
    int getEventNumber() {return eNumber;}
    void setNumberOfParticles(int n) {nParticles=n;}
    int getNumberOfParticles() {return nParticles;}
}; 

#endif