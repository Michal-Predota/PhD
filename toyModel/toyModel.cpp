#include "TMath.h"
#include "TFile.h"
#include "TH1D.h"
#include "TLegend.h"
#include "TStyle.h"
#include "TF1.h"
#include "TPaveText.h"
#include "TCanvas.h"
#include "TLine.h"
#include "TH2D.h"
#include "TGenPhaseSpace.h"
#include "TLorentzVector.h"
#include "TRandom.h"
#include <random>
#include <vector>

class myParticle
{
    public:
    TLorentzVector vec;
    int eNumber;
};

int toyModel()
{
    TH1D *pimSig = new TH1D("pimSig",";q_{inv}(MeV/c);CF",1500,0,1500);
    TH1D *pimBckg = new TH1D("pimBckg",";q_{inv}(MeV/c);CF",1500,0,1500);

    std::vector<TLorentzVector> sigBuffer;
    std::vector<TLorentzVector> bckgBuffer;


    TLorentzVector initialState(0, 0, 0, 3460); // Initial state with energy of 3.46 GeV

    std::vector<double> twoPimState1 = {139.57, 139.57, 0, 0, 139.57, 139.57, 139.57, 938, 939}; //probability ~ 3.99%
    std::vector<double> twoPimState2 = {139.57, 139.57, 0, 0, 139.57, 139.57, 938, 938}; //probability ~ 14.5%
    std::vector<double> twoPimState3 = {139.57, 139.57, 0, 139.57, 139.57, 938, 938};//probability ~ 3%
    std::vector<double> twoPimState4 = {139.57, 139.57, 0, 139.57, 493.7, 938, 938};//probability ~ 18.6%
    std::vector<double> twoPimState5 = {139.57, 139.57, 139.57, 139.57, 938, 938};//probability ~ 48%
    std::vector<double> twoPimState6 = {139.57, 139.57, 139.57, 493.7, 938, 938};//probability ~ 9.5%

    std::vector<double> twoPipState1 = {139.57, 139.57, 139.57, 139.57, 938, 938};//probability ~ 1.2%
    std::vector<double> twoPipState2 = {139.57, 0, 0, 139.57, 139.57, 939, 938};//probability ~ 9.16%
    std::vector<double> twoPipState3 = {139.57, 139.57, 139.57, 939, 938};//probability ~ 48.6%
    std::vector<double> twoPipState4 = {0, 0, 139.57, 139.57, 939, 939};//probability ~ 10%
    std::vector<double> twoPipState5 = {139.57, 139.57, 497.6, 939, 939};//probability ~ 1.6%
    std::vector<double> twoPipState6 = {139.57, 139.57, 939, 939};//probability ~ 24.7%

    
    std::vector<std::vector<double>> twoPimStates = {twoPimState1, twoPimState2, twoPimState3, twoPimState4, twoPimState5, twoPimState6};
    std::vector<std::vector<double>> twoPipStates = {twoPipState1, twoPipState2, twoPipState3, twoPipState4, twoPipState5, twoPipState6};

    std::vector<double> twoPimProbabilities = {0.0399, 0.145, 0.03, 0.186, 0.48, 0.095};
    std::vector<double> twoPipProbabilities = {0.012, 0.0916, 0.486, 0.1, 0.016, 0.247};

    std::random_device rd;
    std::mt19937 gen(rd());
    std::discrete_distribution<int> pimDistribution(twoPimProbabilities.begin(), twoPimProbabilities.end());
    std::discrete_distribution<int> pipDistribution(twoPipProbabilities.begin(), twoPipProbabilities.end());

    TGenPhaseSpace event;
    const int nEvents = 100000;
    for (int i=0; i<nEvents; i++) 
    {
        int channel = pimDistribution(gen);

        if (!event.SetDecay(initialState,twoPimStates[channel].size(),twoPimStates[channel].data())) 
            continue;

        double weight = event.Generate();
        for (int j=0; j<twoPimStates[channel].size(); j++) 
        {

            TLorentzVector* p = event.GetDecay(j);

            double px = p->Px();
            double py = p->Py();
            double pz = p->Pz();
            double E  = p->E();

            if(i == 0) {
                std::cout<<"px: "<<px<<" py: "<<py<< " pz: "<<pz<<" E: "<<E<<std::endl;
            }
        }   
        // Event weight
        // Use weight when filling weighted histograms.
    }







    return 0;
}