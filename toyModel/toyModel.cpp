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
#include "util.cpp"


int toyModel()
{
    TH1D *pimSig = new TH1D("pimSig",";q_{inv}(MeV/c);CF",1500,0,1500);
    TH1D *pimBckg = new TH1D("pimBckg",";q_{inv}(MeV/c);CF",1500,0,1500);
    pimSig->Sumw2();
    pimBckg->Sumw2();


    std::vector<myParticle> sigBuffer;
    std::vector<myEvent> eventBuffer;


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

    std::vector<int> twoPimPids1 = {-211, -211, 22, 22, 211, 211, 211, 2212, 2112};
    std::vector<int> twoPimPids2 = {-211, -211, 22, 22, 211, 211, 2212, 2212};
    std::vector<int> twoPimPids3 = {-211, -211, 22, 211, 211, 2212, 2212};
    std::vector<int> twoPimPids4 = {-211, -211, 22, 211, 321, 2212, 2212};
    std::vector<int> twoPimPids5 = {-211, -211, 211, 211, 2212, 2212};
    std::vector<int> twoPimPids6 = {-211, -211, 211, 321, 2212, 2212};
    
    std::vector<std::vector<double>> twoPimStates = {twoPimState1, twoPimState2, twoPimState3, twoPimState4, twoPimState5, twoPimState6};
    std::vector<std::vector<double>> twoPipStates = {twoPipState1, twoPipState2, twoPipState3, twoPipState4, twoPipState5, twoPipState6};

    std::vector<std::vector<int>> twoPimPids = {twoPimPids1, twoPimPids2, twoPimPids3, twoPimPids4, twoPimPids5, twoPimPids6};

    std::vector<double> twoPimProbabilities = {0.0399, 0.145, 0.03, 0.186, 0.48, 0.095};
    std::vector<double> twoPipProbabilities = {0.012, 0.0916, 0.486, 0.1, 0.016, 0.247};

    std::random_device rd;
    std::mt19937 gen(rd());
    std::discrete_distribution<int> pimDistribution(twoPimProbabilities.begin(), twoPimProbabilities.end());
    std::discrete_distribution<int> pipDistribution(twoPipProbabilities.begin(), twoPipProbabilities.end());

    TGenPhaseSpace genPhaseSpaceEvent;
    const int nEvents = 1e6;
    for (int i=0; i<nEvents; i++) //event loop
    {
        int channel = pimDistribution(gen);

        if (!genPhaseSpaceEvent.SetDecay(initialState,twoPimStates[channel].size(),twoPimStates[channel].data())) 
            continue;

        double weight = genPhaseSpaceEvent.Generate();
        myEvent event(i, weight);
        event.setNumberOfParticles(twoPimStates[channel].size());
        for (int j=0; j<twoPimStates[channel].size(); j++) //particle loop
        {
            TLorentzVector* p = genPhaseSpaceEvent.GetDecay(j);

            if(twoPimPids[channel][j]==-211)
            {
                myParticle part(*p, i, -211, weight);
                sigBuffer.push_back(part);
                event.addPion(part);
            }

        }//end of particle loop

        eventBuffer.push_back(event);
        //############### fill histograms #################//
        if(eventBuffer.size()>20)
        {
            fillBackground(pimBckg, eventBuffer);
        }
        if(sigBuffer.size()>1)//always true because I only generate two pion events
        {
            myPair pair(sigBuffer.at(0), sigBuffer.at(1));
            pimSig->Fill(pair.getQinv(), pair.weight1);
        }
        sigBuffer.clear();
    } //end of event loop


    pimSig->Rebin(15);
    pimBckg->Rebin(15);

    double sigIntegral = pimSig->Integral();//integral because getEntries is fucky when filling with weights
    double bckgIntegral = pimBckg->Integral();
    pimSig->Scale(bckgIntegral);
    pimBckg->Scale(sigIntegral);

    TCanvas *c = new TCanvas("c","c",800,800);
    c->cd();
    pimSig->DrawCopy();
    pimBckg->SetLineColor(kRed);
    pimBckg->Draw("same");

    TCanvas *c1 = new TCanvas("c1","c1",800,800);
    c1->cd();
    pimSig->Divide(pimBckg);
    pimSig->Draw("E");




    return 0;
}