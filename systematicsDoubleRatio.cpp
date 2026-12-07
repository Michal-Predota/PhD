#include "TMath.h"
#include "TFile.h"
#include "TH1D.h"
#include "TH2D.h"
#include "TLegend.h"
#include "TStyle.h"
#include "TF1.h"
#include "TCanvas.h"
#include "TBox.h"
#include "TPaveText.h"
#include "TLine.h"
#include <vector>


TFile *coulomb = new TFile("./coulomb_1_2_fm_LCMS.root","read");
TH1D *coulombCorrection = (TH1D*)coulomb->Get("Coulomb_R_1.000000");

double coulombGausFit(const double *x, const double *pars)
{
	double scale = 0.005068;
	double gaus = TMath::Exp(-pars[1]*pars[1]*x[0]*x[0]*scale*scale);
	double exp = TMath::Exp(-pars[1]*x[0]*scale);
	double kF = coulombCorrection->GetBinContent(coulombCorrection->FindBin(x[0]/1000.0));
	
	return pars[2]*(1-pars[0]+pars[0]*kF*(1+gaus));//pars[0]-lambda, pars[1]-R, pars[2]-normalization
}
double coulombQuadraticGausFit(const double *x, const double *pars)
{
	double scale = 0.005068;
	double gaus = TMath::Exp(-pars[1]*pars[1]*x[0]*x[0]*scale*scale);
	double exp = TMath::Exp(-pars[1]*x[0]*scale);
	double kF = coulombCorrection->GetBinContent(coulombCorrection->FindBin(x[0]/1000.0));
	
	return pars[2]*(1-pars[0]+pars[0]*kF*(1+gaus))+(pars[3]*x[0]*x[0]+pars[4]*x[0]+pars[5]);//pars[0]-lambda, pars[1]-R, pars[2]-normalization, ax^2+bx+c
}
double coulombExpFit(const double *x, const double *pars)
{
	double scale = 0.005068;
	double gaus = TMath::Exp(-pars[1]*pars[1]*x[0]*x[0]*scale*scale);
	double exp = TMath::Exp(-pars[1]*x[0]*scale);
	double kF = coulombCorrection->GetBinContent(coulombCorrection->FindBin(x[0]/1000.0));
	
	return pars[2]*(1-pars[0]+pars[0]*kF*(1+exp));//pars[0]-lambda, pars[1]-R, pars[2]-normalization
}
double coulombQuadraticExpFit(const double *x, const double *pars)
{
	double scale = 0.005068;
	double gaus = TMath::Exp(-pars[1]*pars[1]*x[0]*x[0]*scale*scale);
	double exp = TMath::Exp(-pars[1]*x[0]*scale);
	double kF = coulombCorrection->GetBinContent(coulombCorrection->FindBin(x[0]/1000.0));

	return pars[2]*(1-pars[0]+pars[0]*kF*(1+exp))+(pars[3]*x[0]*x[0]+pars[4]*x[0]+pars[5]);//pars[0]-lambda, pars[1]-R, pars[2]-normalization, ax^2+bx+c
}




using namespace std;

int systematicsDoubleRatio()
{
    gStyle->SetOptStat(0);
    
    //############################## pi- experimental data files for systematic studies ###########################//
    // TFile *defaultFileExp = new TFile("./jobs/wires/analysisPim_2sigma_wires_Buffer10_NoIsGoodEvent_nTracksGT5_-130VertexZ-110_maxDistTo0XYis5_notMdcEdge_noDoubleHits_vertexZ1mmTracksMix_WireDistanceGT4NoSharedMetaAllLayers_beamTiltCorr_AllOwnFiles.root");
    // TFile *sigma1Exp = new TFile("./systematyki/pim/real/analysisPim_1sigma_wires_Buffer10_NoIsGoodEvent_nTracksGT5_-130VertexZ-110_maxDistTo0XYis5_notMdcEdge_noDoubleHits_vertexZ1mmTracksMix_WireDistanceGT4NoSharedMetaAllLayers_beamTiltCorr_AllOwnFiles.root");
    // TFile *sigma3Exp = new TFile("./systematyki/pim/real/analysisPim_3sigma_wires_Buffer10_NoIsGoodEvent_nTracksGT5_-130VertexZ-110_maxDistTo0XYis5_notMdcEdge_noDoubleHits_vertexZ1mmTracksMix_WireDistanceGT4NoSharedMetaAllLayers_beamTiltCorr_AllOwnFiles.root");
    // TFile *lowVertexZDownExp = new TFile("./systematyki/pim/real/analysisPim_2sigma_wires_Buffer10_NoIsGoodEvent_nTracksGT5_-140VertexZ-110_maxDistTo0XYis5_notMdcEdge_noDoubleHits_vertexZ1mmTracksMix_WireDistanceGT4NoSharedMetaAllLayers_beamTiltCorr_AllOwnFiles.root");
    // TFile *lowVertexZUpExp = new TFile("./systematyki/pim/real/analysisPim_2sigma_wires_Buffer10_NoIsGoodEvent_nTracksGT5_-120VertexZ-110_maxDistTo0XYis5_notMdcEdge_noDoubleHits_vertexZ1mmTracksMix_WireDistanceGT4NoSharedMetaAllLayers_beamTiltCorr_AllOwnFiles.root");
    // TFile *highVertexZDownExp = new TFile("./systematyki/pim/real/analysisPim_2sigma_wires_Buffer10_NoIsGoodEvent_nTracksGT5_-130VertexZ-120_maxDistTo0XYis5_notMdcEdge_noDoubleHits_vertexZ1mmTracksMix_WireDistanceGT4NoSharedMetaAllLayers_beamTiltCorr_AllOwnFiles.root");
    // TFile *highVertexZUpExp = new TFile("./systematyki/pim/real/analysisPim_2sigma_wires_Buffer10_NoIsGoodEvent_nTracksGT5_-130VertexZ-100_maxDistTo0XYis5_notMdcEdge_noDoubleHits_vertexZ1mmTracksMix_WireDistanceGT4NoSharedMetaAllLayers_beamTiltCorr_AllOwnFiles.root");
    // TFile *radiusDownExp = new TFile("./systematyki/pim/real/analysisPim_2sigma_wires_Buffer10_NoIsGoodEvent_nTracksGT5_-130VertexZ-110_maxDistTo0XYis4.5_notMdcEdge_noDoubleHits_vertexZ1mmTracksMix_WireDistanceGT4NoSharedMetaAllLayers_beamTiltCorr_AllOwnFiles.root");
    // TFile *radiusUpExp = new TFile("./systematyki/pim/real/analysisPim_2sigma_wires_Buffer10_NoIsGoodEvent_nTracksGT5_-130VertexZ-110_maxDistTo0XYis5.5_notMdcEdge_noDoubleHits_vertexZ1mmTracksMix_WireDistanceGT4NoSharedMetaAllLayers_beamTiltCorr_AllOwnFiles.root");
    // TFile *wireDistanceDownExp = new TFile("./systematyki/pim/real/analysisPim_2sigma_wires_Buffer10_NoIsGoodEvent_nTracksGT5_-130VertexZ-110_maxDistTo0XYis5_notMdcEdge_noDoubleHits_vertexZ1mmTracksMix_WireDistanceGT3NoSharedMetaAllLayers_beamTiltCorr_AllOwnFiles.root");
    // TFile *wireDistanceUpExp = new TFile("./systematyki/pim/real/analysisPim_2sigma_wires_Buffer10_NoIsGoodEvent_nTracksGT5_-130VertexZ-110_maxDistTo0XYis5_notMdcEdge_noDoubleHits_vertexZ1mmTracksMix_WireDistanceGT5NoSharedMetaAllLayers_beamTiltCorr_AllOwnFiles.root");
    //############################## pi+ experimental data files for systematic studies ###########################//
	TFile *defaultFileExp = new TFile("./jobs/wires/analysisPip_2sigma_Buffer10_nTracksGT5_-130VertexZ-110_maxDistTo0XYis5_VertexZ1mmChargedTracksMix_WireDistanceGT4NoSharedMetaAllLayers_ownFiles.root");
    TFile *sigma1Exp = new TFile("./systematyki/pip/real/analysisPip_1sigma_Buffer10_nTracksGT5_-130VertexZ-110_maxDistTo0XYis5_VertexZ1mmChargedTracksMix_WireDistanceGT4NoSharedMetaAllLayers_AllOwnFiles.root");
    TFile *sigma3Exp = new TFile("./systematyki/pip/real/analysisPip_3sigma_Buffer10_nTracksGT5_-130VertexZ-110_maxDistTo0XYis5_VertexZ1mmChargedTracksMix_WireDistanceGT4NoSharedMetaAllLayers_AllOwnFiles.root");
    TFile *lowVertexZDownExp = new TFile("./systematyki/pip/real/analysisPip_2sigma_Buffer10_nTracksGT5_-140VertexZ-110_maxDistTo0XYis5_VertexZ1mmChargedTracksMix_WireDistanceGT4NoSharedMetaAllLayers_AllOwnFiles.root");
    TFile *lowVertexZUpExp = new TFile("./systematyki/pip/real/analysisPip_2sigma_Buffer10_nTracksGT5_-120VertexZ-110_maxDistTo0XYis5_VertexZ1mmChargedTracksMix_WireDistanceGT4NoSharedMetaAllLayers_AllOwnFiles.root");
    TFile *highVertexZDownExp = new TFile("./systematyki/pip/real/analysisPip_2sigma_Buffer10_nTracksGT5_-130VertexZ-120_maxDistTo0XYis5_VertexZ1mmChargedTracksMix_WireDistanceGT4NoSharedMetaAllLayers_AllOwnFiles.root");
    TFile *highVertexZUpExp = new TFile("./systematyki/pip/real/analysisPip_2sigma_Buffer10_nTracksGT5_-130VertexZ-100_maxDistTo0XYis5_VertexZ1mmChargedTracksMix_WireDistanceGT4NoSharedMetaAllLayers_AllOwnFiles.root");
    TFile *radiusDownExp = new TFile("./systematyki/pip/real/analysisPip_2sigma_Buffer10_nTracksGT5_-130VertexZ-110_maxDistTo0XYis4.5_VertexZ1mmChargedTracksMix_WireDistanceGT4NoSharedMetaAllLayers_AllOwnFiles.root");
    TFile *radiusUpExp = new TFile("./systematyki/pip/real/analysisPip_2sigma_Buffer10_nTracksGT5_-130VertexZ-110_maxDistTo0XYis5.5_VertexZ1mmChargedTracksMix_WireDistanceGT4NoSharedMetaAllLayers_AllOwnFiles.root");
    TFile *wireDistanceDownExp = new TFile("./systematyki/pip/real/analysisPip_2sigma_Buffer10_nTracksGT5_-130VertexZ-110_maxDistTo0XYis5_VertexZ1mmChargedTracksMix_WireDistanceGT3NoSharedMetaAllLayers_AllOwnFiles.root");
    TFile *wireDistanceUpExp = new TFile("./systematyki/pip/real/analysisPip_2sigma_Buffer10_nTracksGT5_-130VertexZ-110_maxDistTo0XYis5_VertexZ1mmChargedTracksMix_WireDistanceGT5NoSharedMetaAllLayers_AllOwnFiles.root");
    //############################## pi- simulated data files for systematic studies ###########################//
	// TFile *defaultFileSim = new TFile("./jobs/smash/analysisSmashPim_2sigma_Buffer20_NoIsGoodEvent_nTracksGT5_-130VertexZ-110_maxDistTo0XYis5_VertexZ1mmChargedTracksMix_wireDistanceGT4NoSharedMetaAllLayers_AllOwnFiles.root");
    // TFile *sigma1Sim = new TFile("./systematyki/pim/sim/analysisSmashPim_1sigma_Buffer20_NoIsGoodEvent_nTracksGT5_-130VertexZ-110_maxDistTo0XYis5_VertexZ1mmChargedTracksMix_wireDistanceGT4NoSharedMetaAllLayers_AllOwnFiles.root");
    // TFile *sigma3Sim = new TFile("./systematyki/pim/sim/analysisSmashPim_3sigma_Buffer20_NoIsGoodEvent_nTracksGT5_-130VertexZ-110_maxDistTo0XYis5_VertexZ1mmChargedTracksMix_wireDistanceGT4NoSharedMetaAllLayers_AllOwnFiles.root");
    // TFile *lowVertexZDownSim = new TFile("./systematyki/pim/sim/analysisSmashPim_2sigma_Buffer20_NoIsGoodEvent_nTracksGT5_-140VertexZ-110_maxDistTo0XYis5_VertexZ1mmChargedTracksMix_wireDistanceGT4NoSharedMetaAllLayers_AllOwnFiles.root");
    // TFile *lowVertexZUpSim = new TFile("./systematyki/pim/sim/analysisSmashPim_2sigma_Buffer20_NoIsGoodEvent_nTracksGT5_-120VertexZ-110_maxDistTo0XYis5_VertexZ1mmChargedTracksMix_wireDistanceGT4NoSharedMetaAllLayers_AllOwnFiles.root");
    // TFile *highVertexZDownSim = new TFile("./systematyki/pim/sim/analysisSmashPim_2sigma_Buffer20_NoIsGoodEvent_nTracksGT5_-130VertexZ-120_maxDistTo0XYis5_VertexZ1mmChargedTracksMix_wireDistanceGT4NoSharedMetaAllLayers_AllOwnFiles.root");
    // TFile *highVertexZUpSim = new TFile("./systematyki/pim/sim/analysisSmashPim_2sigma_Buffer20_NoIsGoodEvent_nTracksGT5_-130VertexZ-100_maxDistTo0XYis5_VertexZ1mmChargedTracksMix_wireDistanceGT4NoSharedMetaAllLayers_AllOwnFiles.root");
    // TFile *radiusDownSim = new TFile("./systematyki/pim/sim/analysisSmashPim_2sigma_Buffer20_NoIsGoodEvent_nTracksGT5_-130VertexZ-110_maxDistTo0XYis4.5_VertexZ1mmChargedTracksMix_wireDistanceGT4NoSharedMetaAllLayers_AllOwnFiles.root");
    // TFile *radiusUpSim = new TFile("./systematyki/pim/sim/analysisSmashPim_2sigma_Buffer20_NoIsGoodEvent_nTracksGT5_-130VertexZ-110_maxDistTo0XYis5.5_VertexZ1mmChargedTracksMix_wireDistanceGT4NoSharedMetaAllLayers_AllOwnFiles.root");
    // TFile *wireDistanceDownSim = new TFile("./systematyki/pim/sim/analysisSmashPim_2sigma_Buffer20_NoIsGoodEvent_nTracksGT5_-130VertexZ-110_maxDistTo0XYis5_VertexZ1mmChargedTracksMix_wireDistanceGT3NoSharedMetaAllLayers_AllOwnFiles.root");
    // TFile *wireDistanceUpSim = new TFile("./systematyki/pim/sim/analysisSmashPim_2sigma_Buffer20_NoIsGoodEvent_nTracksGT5_-130VertexZ-110_maxDistTo0XYis5_VertexZ1mmChargedTracksMix_wireDistanceGT5NoSharedMetaAllLayers_AllOwnFiles.root");
    //############################## pi+ simulated data files for systematic studies ###########################//
	TFile *defaultFileSim = new TFile("./jobs/smash/analysisSmashPip_2sigma_Buffer20_NoIsGoodEvent_nTracksGT5_-130VertexZ-110_maxDistTo0XYis5_VertexZ1mmChargedTracksMix_WireDistanceGT4NoSharedMetaAllLayers_AllOwnFiles.root");
    TFile *sigma1Sim = new TFile("./systematyki/pip/sim/analysisSmashPip_1sigma_Buffer20_NoIsGoodEvent_nTracksGT5_-130VertexZ-110_maxDistTo0XYis5_VertexZ1mmChargedTracksMix_WireDistanceGT4NoSharedMetaAllLayers_AllOwnFiles.root");
    TFile *sigma3Sim = new TFile("./systematyki/pip/sim/analysisSmashPip_3sigma_Buffer20_NoIsGoodEvent_nTracksGT5_-130VertexZ-110_maxDistTo0XYis5_VertexZ1mmChargedTracksMix_WireDistanceGT4NoSharedMetaAllLayers_AllOwnFiles.root");
    TFile *lowVertexZDownSim = new TFile("./systematyki/pip/sim/analysisSmashPip_2sigma_Buffer20_NoIsGoodEvent_nTracksGT5_-140VertexZ-110_maxDistTo0XYis5_VertexZ1mmChargedTracksMix_WireDistanceGT4NoSharedMetaAllLayers_AllOwnFiles.root");
    TFile *lowVertexZUpSim = new TFile("./systematyki/pip/sim/analysisSmashPip_2sigma_Buffer20_NoIsGoodEvent_nTracksGT5_-120VertexZ-110_maxDistTo0XYis5_VertexZ1mmChargedTracksMix_WireDistanceGT4NoSharedMetaAllLayers_AllOwnFiles.root");
    TFile *highVertexZDownSim = new TFile("./systematyki/pip/sim/analysisSmashPip_2sigma_Buffer20_NoIsGoodEvent_nTracksGT5_-130VertexZ-120_maxDistTo0XYis5_VertexZ1mmChargedTracksMix_WireDistanceGT4NoSharedMetaAllLayers_AllOwnFiles.root");
    TFile *highVertexZUpSim = new TFile("./systematyki/pip/sim/analysisSmashPip_2sigma_Buffer20_NoIsGoodEvent_nTracksGT5_-130VertexZ-100_maxDistTo0XYis5_VertexZ1mmChargedTracksMix_WireDistanceGT4NoSharedMetaAllLayers_AllOwnFiles.root");
    TFile *radiusDownSim = new TFile("./systematyki/pip/sim/analysisSmashPip_2sigma_Buffer20_NoIsGoodEvent_nTracksGT5_-130VertexZ-110_maxDistTo0XYis4.5_VertexZ1mmChargedTracksMix_WireDistanceGT4NoSharedMetaAllLayers_AllOwnFiles.root");
    TFile *radiusUpSim = new TFile("./systematyki/pip/sim/analysisSmashPip_2sigma_Buffer20_NoIsGoodEvent_nTracksGT5_-130VertexZ-110_maxDistTo0XYis5.5_VertexZ1mmChargedTracksMix_WireDistanceGT4NoSharedMetaAllLayers_AllOwnFiles.root");
    TFile *wireDistanceDownSim = new TFile("./systematyki/pip/sim/analysisSmashPip_2sigma_Buffer20_NoIsGoodEvent_nTracksGT5_-130VertexZ-110_maxDistTo0XYis5_VertexZ1mmChargedTracksMix_WireDistanceGT3NoSharedMetaAllLayers_AllOwnFiles.root");
    TFile *wireDistanceUpSim = new TFile("./systematyki/pip/sim/analysisSmashPip_2sigma_Buffer20_NoIsGoodEvent_nTracksGT5_-130VertexZ-110_maxDistTo0XYis5_VertexZ1mmChargedTracksMix_WireDistanceGT5NoSharedMetaAllLayers_AllOwnFiles.root");

    vector<TFile*> filesExp = {sigma1Exp, sigma3Exp, lowVertexZDownExp, lowVertexZUpExp, highVertexZDownExp, highVertexZUpExp, radiusDownExp, radiusUpExp, wireDistanceDownExp, wireDistanceUpExp};
    vector<TFile*> filesSim = {sigma1Sim, sigma3Sim, lowVertexZDownSim, lowVertexZUpSim, highVertexZDownSim, highVertexZUpSim, radiusDownSim, radiusUpSim, wireDistanceDownSim, wireDistanceUpSim};
    vector<const char*> cfNames = {"sigma1", "sigma3", "lowVertexZDown", "lowVertexZUp", "highVertexZDown", "highVertexZUp", "radiusDown", "radiusUp", "wireDistanceDown", "wireDistanceUp"};
    vector<TH1D*> variedSigExp;
    vector<TH1D*> variedBckgExp;
    vector<TH1D*> variedCFExp;
    vector<TH1D*> variedSigSim;
    vector<TH1D*> variedBckgSim;
    vector<TH1D*> variedCFSim;


	TH1D *sigExp = new TH1D("signalExp","signal",1500,0,1500);
	TH1D *bckgExp = new TH1D("backgroundExp","background",1500,0,1500);
	TH1D *sigSim = new TH1D("signalSim","signal",1500,0,1500);
	TH1D *bckgSim = new TH1D("backgroundSim","background",1500,0,1500);
	sigExp->Sumw2(true);
	bckgExp->Sumw2(true);
	sigSim->Sumw2(true);
	bckgSim->Sumw2(true);
    bool isPim = false, isPip = false;

	char SigName[20];
	char BckgName[20];
    for(int i=1; i<10; i++)
	{
        for(int j=1; j<10; j++)
		{	
			if(std::string(defaultFileExp->GetName()).find("Pim")!=string::npos || std::string(defaultFileExp->GetName()).find("pim")!=string::npos)
			{
				sprintf(SigName, "PimSig_%d%d",i,j);
				sprintf(BckgName, "PimBckg_%d%d",i,j);
                isPim = true;
			}
			else if(std::string(defaultFileExp->GetName()).find("Pip")!=string::npos || std::string(defaultFileExp->GetName()).find("pip")!=string::npos)
			{
				sprintf(SigName, "PipSig_%d%d",i,j);
				sprintf(BckgName, "PipBckg_%d%d",i,j);
                isPip = true;
			}
			else if(std::string(defaultFileExp->GetName()).find("Proton")!=string::npos || std::string(defaultFileExp->GetName()).find("proton")!=string::npos)
			{
				sprintf(SigName, "ProtonSig_%d%d",i,j);
				sprintf(BckgName, "ProtonBckg_%d%d",i,j);
			}
			else
			{
				sprintf(SigName, "PimSig_%d%d",i,j);
				sprintf(BckgName, "PimBckg_%d%d",i,j);	
			}

			TH1D* tempSigExp = (TH1D*)defaultFileExp->Get(SigName);
			TH1D* tempBckgExp = (TH1D*)defaultFileExp->Get(BckgName);
			TH1D* tempSigSim = (TH1D*)defaultFileSim->Get(SigName);
			TH1D* tempBckgSim = (TH1D*)defaultFileSim->Get(BckgName);

			if(tempSigExp)
			{
				sigExp->Add(tempSigExp);
				bckgExp->Add(tempBckgExp);
			}
			if(tempSigSim)
			{
				sigSim->Add(tempSigSim);
				bckgSim->Add(tempBckgSim);
			}
		}
    }
	sigExp->Rebin(15);
	bckgExp->Rebin(15);
	sigSim->Rebin(15);
	bckgSim->Rebin(15);
	
	TH1D *defaultCFExp = new TH1D(*sigExp);
	defaultCFExp->SetNameTitle("Exp", "");
	defaultCFExp->GetXaxis()->SetTitle("q_{inv} (MeV/c)");
	defaultCFExp->GetYaxis()->SetTitle("CF");
	TH1D *defaultCFSim = new TH1D(*sigSim);
	defaultCFSim->SetNameTitle("Sim", "");
	defaultCFSim->GetXaxis()->SetTitle("q_{inv} (MeV/c)");
	defaultCFSim->GetYaxis()->SetTitle("CF");

	defaultCFExp->Divide(bckgExp);
    int cntExp=0;
	double averageExp=0;	
    if(isPim)
    {
        for(int i=defaultCFExp->FindBin(250); i<=defaultCFExp->FindBin(300); i++)//for experimental data and SMASH
        {
            cntExp++;
            averageExp+=defaultCFExp->GetBinContent(i);
        }
        averageExp/=cntExp;
        defaultCFExp->Scale(1/averageExp);
    }
    else if(isPip)
    {
        for(int i=defaultCFExp->FindBin(150); i<=defaultCFExp->FindBin(250); i++)//for experimental data and SMASH
        {
            cntExp++;
            averageExp+=defaultCFExp->GetBinContent(i);
        }
        averageExp/=cntExp;
        defaultCFExp->Scale(1/averageExp);
    }

	defaultCFSim->Divide(bckgSim);

    int cntSim=0;
	double averageSim=0;	
    if(isPim)
    {
        for(int i=defaultCFSim->FindBin(250); i<=defaultCFSim->FindBin(300); i++)//for experimental data and SMASH
        {
            cntSim++;
            averageSim+=defaultCFSim->GetBinContent(i);
        }
        averageSim/=cntSim;
        defaultCFSim->Scale(1/averageSim);
    }
    else if(isPip)
    {
        for(int i=defaultCFSim->FindBin(150); i<=defaultCFSim->FindBin(250); i++)//for experimental data and SMASH
        {
            cntSim++;
            averageSim+=defaultCFSim->GetBinContent(i);
        }
        averageSim/=cntSim;
        defaultCFSim->Scale(1/averageSim);
    }

    //################################# cfs for systematic studies ###########################

    char cfName[50];
    for(int f=0; f<filesExp.size(); f++)
    {
        sprintf(cfName,"%sSigExp", cfNames.at(f));
        variedSigExp.push_back(new TH1D(cfName,cfName,1500,0,1500));
        sprintf(cfName,"%sBckgExp", cfNames.at(f));
        variedBckgExp.push_back(new TH1D(cfName,cfName,1500,0,1500));
        sprintf(cfName,"%sSigSim", cfNames.at(f));
        variedSigSim.push_back(new TH1D(cfName,cfName,1500,0,1500));
        sprintf(cfName,"%sBckgSim", cfNames.at(f));
        variedBckgSim.push_back(new TH1D(cfName,cfName,1500,0,1500));
        
        variedSigExp.back()->Sumw2();
        variedBckgExp.back()->Sumw2();
        variedSigSim.back()->Sumw2();
        variedBckgSim.back()->Sumw2();
        for(int i=1; i<10; i++)
	    {
            for(int j=1; j<10; j++)
		    {	
                if(std::string(filesExp.at(f)->GetName()).find("Pim")!=string::npos || std::string(filesExp.at(f)->GetName()).find("pim")!=string::npos)
                {
                    sprintf(SigName, "PimSig_%d%d",i,j);
                    sprintf(BckgName, "PimBckg_%d%d",i,j);
                }
                else if(std::string(filesExp.at(f)->GetName()).find("Pip")!=string::npos || std::string(filesExp.at(f)->GetName()).find("pip")!=string::npos)
                {
                    sprintf(SigName, "PipSig_%d%d",i,j);
                    sprintf(BckgName, "PipBckg_%d%d",i,j);
                }
                else if(std::string(filesExp.at(f)->GetName()).find("Proton")!=string::npos || std::string(filesExp.at(f)->GetName()).find("proton")!=string::npos)
                {
                    sprintf(SigName, "ProtonSig_%d%d",i,j);
                    sprintf(BckgName, "ProtonBckg_%d%d",i,j);
                }
                else
                {
                    sprintf(SigName, "PimSig_%d%d",i,j);
                    sprintf(BckgName, "PimBckg_%d%d",i,j);	
                }
                TH1D* tempSigExp = (TH1D*)filesExp.at(f)->Get(SigName);
                TH1D* tempBckgExp = (TH1D*)filesExp.at(f)->Get(BckgName);
                TH1D* tempSigSim = (TH1D*)filesSim.at(f)->Get(SigName);
                TH1D* tempBckgSim = (TH1D*)filesSim.at(f)->Get(BckgName);

                if(tempSigExp)
                {
                    variedSigExp.at(f)->Add(tempSigExp);
                    variedBckgExp.at(f)->Add(tempBckgExp);
                }
                if(tempSigSim)
                {
                    variedSigSim.at(f)->Add(tempSigSim);
                    variedBckgSim.at(f)->Add(tempBckgSim);
                }
		    }
        }
        variedSigExp.at(f)->Rebin(15);
        variedBckgExp.at(f)->Rebin(15);
        variedCFExp.push_back(new TH1D(*variedSigExp.at(f)));
        variedCFExp.at(f)->Divide(variedBckgExp.at(f));
        double averageVarExp = 0;
        int cntVarExp = 0;
 
        if(isPim)
        {
            for(int i=variedCFExp.at(f)->FindBin(250); i<=variedCFExp.at(f)->FindBin(300); i++)//for experimental data and SMASH
            {
                cntVarExp++;
                averageVarExp+=variedCFExp.at(f)->GetBinContent(i);
            }
            averageVarExp/=cntVarExp;
            variedCFExp.at(f)->Scale(1/averageVarExp);
        }
        else if(isPip)
        {
            for(int i=variedCFExp.at(f)->FindBin(150); i<=variedCFExp.at(f)->FindBin(250); i++)//for experimental data and SMASH
            {
                cntVarExp++;
                averageVarExp+=variedCFExp.at(f)->GetBinContent(i);
            }
            averageVarExp/=cntVarExp;
            variedCFExp.at(f)->Scale(1/averageVarExp);
        }
        
        variedSigSim.at(f)->Rebin(15);
        variedBckgSim.at(f)->Rebin(15);
        variedCFSim.push_back(new TH1D(*variedSigSim.at(f)));
        variedCFSim.at(f)->Divide(variedBckgSim.at(f));
        double averageVarSim = 0;
        int cntVarSim = 0;
 
        if(isPim)
        {
            for(int i=variedCFSim.at(f)->FindBin(250); i<=variedCFSim.at(f)->FindBin(300); i++)//for experimental data and SMASH
            {
                cntVarSim++;
                averageVarSim+=variedCFSim.at(f)->GetBinContent(i);
            }
            averageVarSim/=cntVarSim;
            variedCFSim.at(f)->Scale(1/averageVarSim);
        }
        else if(isPip)
        {
            for(int i=variedCFSim.at(f)->FindBin(150); i<=variedCFSim.at(f)->FindBin(250); i++)//for experimental data and SMASH
            {
                cntVarSim++;
                averageVarSim+=variedCFSim.at(f)->GetBinContent(i);
            }
            averageVarSim/=cntVarSim;
            variedCFSim.at(f)->Scale(1/averageVarSim);
        }
    }

    defaultCFExp->Divide(defaultCFSim);
    for(int i=0; i<variedCFExp.size(); i++)
    {
        variedCFExp.at(i)->Divide(variedCFSim.at(i));
    }

    //######################### calculate vector with systematic uncertainties #######################

    vector<vector<double>> differences(filesExp.size());
    vector<double> errors;
    for(int f=0; f<filesExp.size(); f++)
    {
        for(int i=1; i<=defaultCFExp->GetNbinsX(); i++)
        {
            double difference = defaultCFExp->GetBinContent(i) - variedCFExp.at(f)->GetBinContent(i);
            differences.at(f).push_back(difference);
        }
    }

    for(int i=0; i<differences.at(0).size(); i++)
    {
        double val = 0;
        for(int j=0; j<differences.size(); j++)
        {
            val += TMath::Power(differences.at(j).at(i), 2);
        }
        double error = TMath::Sqrt(val/differences.size());
        errors.push_back(error);
    }


    for(int f = 0; f < differences.size(); f++)
    {
        double maxDiff = 0;
        double sum2 = 0;
        int maxBin = 0;
        int zeroBins = 0;

        for(int i = 0; i < differences[f].size(); i++)
        {
            double d = abs(differences[f][i]);

            sum2 += d*d;

            if(d > maxDiff)
            {
                maxDiff = d;
                maxBin = i+1;
            }

            if(variedCFExp[f]->GetBinContent(i+1) == 0)
                zeroBins++;
        }

        cout << cfNames[f]
            << " | RMS = " << sqrt(sum2/differences[f].size())
            << " | max diff = " << maxDiff
            << " | max bin = " << maxBin
            << " | zero bins = " << zeroBins
            << endl;
    }





    TH1D* sysHist = (TH1D*)defaultCFExp->Clone("sysHist");
    sysHist->Reset();

    for(int i = 1; i <= sysHist->GetNbinsX(); i++)
    {
      sysHist->SetBinContent(i, errors[i-1]);
    }


    TCanvas* c1 = new TCanvas("c1", "Correlation function", 1000, 1000);
    c1->cd();
    defaultCFExp->SetMarkerStyle(20);
    defaultCFExp->SetMarkerSize(0.8);
    defaultCFExp->SetMarkerColor(kBlack);
    defaultCFExp->SetLineColor(kBlack);
    c1->SetLeftMargin(0.12);
    if(isPim)
    {
        defaultCFExp->GetXaxis()->SetRangeUser(0, 400);
        defaultCFExp->GetYaxis()->SetRangeUser(0.4, 1.6);
    }
    else if(isPip)
    {
        defaultCFExp->GetXaxis()->SetRangeUser(0, 400);
        defaultCFExp->GetYaxis()->SetRangeUser(0.5, 1.5);
    }
    else
    {
        defaultCFExp->GetXaxis()->SetRangeUser(0, 400);
        defaultCFExp->GetYaxis()->SetRangeUser(0.6, 1.6);
    }
    defaultCFExp->GetXaxis()->SetTitle("q_{inv} (MeV/c)");
    defaultCFExp->GetYaxis()->SetTitle("CF");

    defaultCFExp->Draw("E1");

    // Systematic uncertainty boxes
    for(int i = 1; i <= defaultCFExp->GetNbinsX(); i++)
    {
        double x = defaultCFExp->GetBinCenter(i);
        double y = defaultCFExp->GetBinContent(i);
        double ex = defaultCFExp->GetBinWidth(i) / 2.5;
        double ey = sysHist->GetBinContent(i);
        if(x>400)
            break;

        TBox* box = new TBox(x-ex, y-ey, x+ex, y+ey);

        box->SetFillColor(TColor::GetColor("#E8A0A0"));
        box->SetFillStyle(1001);
        box->SetLineColor(TColor::GetColor("#D98B8B"));
        box->SetLineWidth(1);

        box->Draw("same");
    }
    

	TPaveText *t = new TPaveText(250,1.1,400,1.3);
    if(isPim)
    {
        t->SetX1(250);
        t->SetX2(400);
        t->SetY1(1.1);
        t->SetY2(1.3);
    }
    else if(isPip)
    {
        t->SetX1(250);
        t->SetX2(400);
        t->SetY1(1.05);
        t->SetY2(1.15);
    }
	t->SetTextAlign(12); // left horizontally, centered vertically
	t->AddText("p+p at #sqrt{s} = 3.46 GeV");
	t->AddText("HADES work in progress");
	t->AddText("nTrack#geq 6");
	t->SetBorderSize(0);
	t->SetFillStyle(0);


	TLine *line = new TLine(2,1,400,1);
	line->SetLineColor(kAzure-3);
	line->SetLineStyle(9);

    defaultCFExp->Draw("E1 SAME");
    t->Draw("same");
	line->Draw();
    char fileName[100];
    if(isPim)
        sprintf(fileName, "./randomShit/double_ratio_correlation_with_systematics_pim.pdf");
    else if(isPip)
        sprintf(fileName, "./randomShit/double_ratio_correlation_with_systematics_pip.pdf");
    else
        sprintf(fileName, "./randomShit/double_ratio_correlation_with_systematics.pdf");
    c1->SaveAs(fileName);
    

   // c1->SaveAs("correlation_with_systematics.png");
    TCanvas *cVar = new TCanvas("cVar", "Systematic variations", 1000, 800);
    defaultCFExp->SetMarkerStyle(20);
    defaultCFExp->SetMarkerColor(kBlack);
    defaultCFExp->Draw("E1");

    int colors[] = {kRed, kRed+2, kBlue, kBlue+2, kGreen+2, kGreen+3, kMagenta, kMagenta+2, kOrange+8, kOrange+4};

    TLegend *legend = new TLegend(0.60, 0.60, 0.89, 0.89);
    for(int f = 0; f < variedCFExp.size(); f++)
    {
        variedCFExp[f]->SetLineColor(colors[f]);
        variedCFExp[f]->SetLineWidth(2);
        variedCFExp[f]->Draw("HIST SAME");
        legend->AddEntry(variedCFExp[f], cfNames[f], "lp");
    }

    defaultCFExp->Draw("H SAME");
    legend->SetFillStyle(0);
    legend->Draw();  
//######################### perform fitting with systematic uncertainties #######################
    TH1D* cfFit = (TH1D*)defaultCFExp->Clone("cfFit");

    for(int i = 1; i <= cfFit->GetNbinsX(); i++)
    {
        double stat = defaultCFExp->GetBinError(i);
        double sys = sysHist->GetBinContent(i);

        double total = TMath::Sqrt(stat*stat + sys*sys);

        cfFit->SetBinError(i, total);
    }



    //######################### FITTING #########################

    double fitMin;
    double fitMax;
    if(isPim)
    {
        fitMin = 20.0;
        fitMax = 320.0;
    }
    else if(isPip)
    {
        fitMin = 20.0;
        fitMax = 250.0;
    }

    // Gaussian Bowler-Sinyukov
    TF1 *fitGauss = new TF1("fitGauss",coulombGausFit,fitMin,fitMax,3);

    fitGauss->SetParameters(0.6, 5.0, 1.0);
    fitGauss->SetParNames("lambda", "R", "Norm");

    fitGauss->SetParLimits(0, 0.0, 1.0);
    fitGauss->SetParLimits(1, 0.1, 15.0);

    // Gaussian + quadratic background
    TF1 *fitGaussQuad = new TF1("fitGaussQuad",coulombQuadraticGausFit,fitMin,fitMax,6);

    fitGaussQuad->SetParameters(0.6, 5.0, 1.0, 0.0, 0.0, 0.0);
    fitGaussQuad->SetParNames("lambda", "R", "Norm", "a", "b", "c");

    fitGaussQuad->SetParLimits(0, 0.0, 1.0);
    fitGaussQuad->SetParLimits(1, 0.1, 15.0);

    // Exponential Bowler-Sinyukov
    TF1 *fitExp = new TF1("fitExp",coulombExpFit,fitMin,fitMax,3);

    fitExp->SetParameters(0.6, 5.0, 1.0);
    fitExp->SetParNames("lambda", "R", "Norm");

    fitExp->SetParLimits(0, 0.0, 1.0);
    fitExp->SetParLimits(1, 0.1, 15.0);

    // Exponential + quadratic background
    TF1 *fitExpQuad = new TF1("fitExpQuad",coulombQuadraticExpFit,fitMin,fitMax,6);

    fitExpQuad->SetParameters(0.6, 5.0, 1.0, 0.0, 0.0, 0.0);
    fitExpQuad->SetParNames("lambda", "R", "Norm", "a", "b", "c");

    fitExpQuad->SetParLimits(0, 0.0, 1.0);
    fitExpQuad->SetParLimits(1, 0.1, 15.0);

    cfFit->Fit(fitGauss, "REM");
    cfFit->Fit(fitGaussQuad, "REM");
    cfFit->Fit(fitExp, "REM");
    cfFit->Fit(fitExpQuad, "REM");

    fitGauss->SetLineColor(kRed);
    fitGaussQuad->SetLineColor(kBlue);
    fitExp->SetLineColor(kGreen+2);
    fitExpQuad->SetLineColor(kMagenta);

    TCanvas *cFit = new TCanvas("cFit", "Fitting", 1000, 1000);
    cFit->SetLeftMargin(0.12);
    cFit->cd();

    defaultCFExp->Draw("E1");
    for(int i = 1; i <= defaultCFExp->GetNbinsX(); i++)
    {
        double x = defaultCFExp->GetBinCenter(i);
        double y = defaultCFExp->GetBinContent(i);
        double ex = defaultCFExp->GetBinWidth(i) / 2.5;
        double ey = sysHist->GetBinContent(i);
        if(x>400)
            break;

        TBox* box = new TBox(x-ex, y-ey, x+ex, y+ey);

        box->SetFillColor(TColor::GetColor("#E8A0A0"));
        box->SetFillStyle(1001);
        box->SetLineColor(TColor::GetColor("#D98B8B"));
        box->SetLineWidth(1);

        box->Draw("same");
    }
    defaultCFExp->Draw("E1 SAME");


    fitGauss->Draw("same");
    fitGaussQuad->Draw("same");
    TLegend *legendFit = new TLegend(0.60, 0.60, 0.89, 0.89);
    legendFit->SetFillColor(0);
    legendFit->SetFillStyle(0); 
    legendFit->SetBorderSize(0);
    legendFit->AddEntry(fitGauss, "Gaussian Bowler-Sinyukov", "l");
    legendFit->AddEntry(fitGaussQuad, "Gaussian + quadratic background", "l");

    legendFit->SetX1(0.50);
    legendFit->SetX2(0.89);
    legendFit->SetY1(0.20);
    legendFit->SetY2(0.39);
    
    t->Draw("same");
    legendFit->Draw();
	line->Draw();


    if(isPim)
        sprintf(fileName, "./randomShit/double_ratio_correlation_with_systematics_fit_pim.pdf");
    else if(isPip)
        sprintf(fileName, "./randomShit/double_ratio_correlation_with_systematics_fit_pip.pdf");

    cFit->SaveAs(fileName);

    return 0;
}