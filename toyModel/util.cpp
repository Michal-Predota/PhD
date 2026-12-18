#include "myParticle.h"
#include "myPair.h"
#include "myEvent.h"
#include "TH1D.h"
#include <vector>



void fillBackground(TH1D *h, std::vector<myEvent> &events)
{
    for(int i=0; i<events.size(); i++)
    {
        for(int j=i+1; j<events.size(); j++)
        {
            double weight1 = events.at(i).getWeight();
            double weight2 = events.at(j).getWeight();
            if(events.at(i).getEventNumber()==events.at(j).getEventNumber())    
                continue;
            if(events.at(i).getNumberOfParticles()!=events.at(j).getNumberOfParticles())//only mix same multiplicity states
                continue;
            for(const auto & pion1 : events.at(i).getPions())
            {
                for(const auto & pion2 : events.at(j).getPions())
                {
                    myPair pair(pion1, pion2);
                    h->Fill(pair.getQinv(), weight1*weight2);//weight for mixed pair is the product of both weights
                }
            }
        }
    }
    events.clear();
}


void fillBackground(TH1D *h, std::vector<myParticle> &vec)
{
    for(int i=0; i<vec.size(); i++)
    {
        for(int j=i+1; j<vec.size(); j++)
        {
            if(vec.at(i).getEventNumber()!=vec.at(j).getEventNumber())
            {
                myPair pair(vec.at(i), vec.at(j));
                h->Fill(pair.getQinv(), pair.weight1*pair.weight2);//weight for mixed pair is the product of both weights
            }
        }
    }
    vec.clear();
}