    #include "TLorentzVector.h"
    #include <vector>
    #include "TH1D.h"

    class myParticle
    {
        public:
        TLorentzVector vec;
        int eNumber;
        int pid;
        double weight;

        myParticle() = delete;
        myParticle(TLorentzVector tlv, int e, int id, double w) : vec(tlv), eNumber(e), pid(id), weight(w) {}
    };

    class myPair
    {
        public:
        myParticle p1, p2;
        double weight1, weight2;

        myPair() = delete;
        myPair(myParticle _p1, myParticle _p2) :p1(_p1), p2(_p2) {weight1=_p1.weight, weight2=_p2.weight;}

        double getQinv()
        {
            TLorentzVector tlv1 = p1.vec;
            TLorentzVector tlv2 = p2.vec;

            double dpx = tlv1.Px()-tlv2.Px();
            double dpy = tlv1.Py()-tlv2.Py();
            double dpz = tlv1.Pz()-tlv2.Pz();
            double dE = tlv1.E()-tlv2.E();

            double q_inv = TMath::Sqrt(dpx*dpx+dpy*dpy+dpz*dpz-dE*dE);

            return q_inv;
        }
    };


    void fillBackground(TH1D *h, std::vector<myParticle> &vec)
    {
        for(int i=0; i<vec.size(); i++)
        {
            for(int j=i+1; j<vec.size(); j++)
            {
                if(vec.at(i).eNumber!=vec.at(j).eNumber)
                {
                    myPair pair(vec.at(i), vec.at(j));
                    h->Fill(pair.getQinv(), pair.weight1*pair.weight2);//weight for mixed pair is the product of both weights
                }
            }
        }
        vec.clear();
    }