#ifndef MYPARIR_H
#define MYPAIR_H

#include "myParticle.h"

class myPair
{
    public:
    myParticle p1, p2;
    double weight1, weight2;
    double px1, px2, py1, py2, pz1, pz2, e1, e2, qOut, qSide, qLong, qInv, qTransverse;

    myPair() = delete;
    myPair(myParticle _p1, myParticle _p2);

    void calculateLCMSDynamics();
    double getQinv() const {return qInv;};
    double getQout() const {return qOut;};
    double getQside() const {return qSide;};
    double getQlong() const {return qLong;};
    double getQtransverse() const {return qTransverse;};
};

#endif