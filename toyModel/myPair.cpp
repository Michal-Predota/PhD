#include "myPair.h"

myPair::myPair(myParticle _p1, myParticle _p2) :p1(_p1), p2(_p2), px1(p1.getTLV().Px()), px2(p2.getTLV().Px()),
    py1(p1.getTLV().Py()), py2(p2.getTLV().Py()),
    pz1(p1.getTLV().Pz()), pz2(p2.getTLV().Pz()), 
    e1(p1.getTLV().E()), e2(p2.getTLV().E())
{weight1=_p1.getWeight(), weight2=_p2.getWeight();}

void myPair::calculateLCMSDynamics() //boost the pair to the LCMS
{
    double tPx = px1+px2;
    double tPy = py1+py2;
    double tPz = pz1+pz2;
    double tE = e1+e2;
    double tPt = tPx*tPx+tPy*tPy;
    double tMt = tE*tE-tPz*tPz;
    tMt = TMath::Sqrt(tMt);
    tPt = TMath::Sqrt(tPt);
    double tBeta = tPz/tE;
    double tGamma = tE/tMt;

    double particle1lcms_pz = tGamma*(pz1-tBeta*e1);
    double particle1lcms_e = tGamma*(e1-tBeta*pz1);
    double particle2lcms_pz = tGamma*(pz2-tBeta*e2);
    double particle2lcms_e = tGamma*(e2-tBeta*pz2);

    double particle1lcms_px = (px1*tPx+py1*tPy)/tPt;
    double particle1lcms_py = (-px1*tPy+py1*tPx)/tPt;
    double particle2lcms_px = (px2*tPx+py2*tPy)/tPt;
    double particle2lcms_py = (-px2*tPy+py2*tPx)/tPt;

    qOut = std::abs(particle1lcms_px-particle2lcms_px);
    qSide = std::abs(particle1lcms_py-particle2lcms_py);
    qLong = std::abs(particle1lcms_pz-particle2lcms_pz);

    double mDe = particle1lcms_e-particle2lcms_e;

    qInv = TMath::Sqrt(qOut*qOut+qSide*qSide+qLong*qLong-mDe*mDe);
    qTransverse = TMath::Sqrt(qOut*qOut+qSide*qSide);
}

