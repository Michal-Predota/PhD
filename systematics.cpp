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

int systematics()
{
    gStyle->SetOptStat(0);
    
    //############################## pi- experimental data files for systematic studies ###########################//
    TFile *defaultFile = new TFile("./jobs/wires/analysisPim_2sigma_wires_Buffer10_NoIsGoodEvent_nTracksGT5_-130VertexZ-110_maxDistTo0XYis5_notMdcEdge_noDoubleHits_vertexZ1mmTracksMix_WireDistanceGT4NoSharedMetaAllLayers_beamTiltCorr_AllOwnFiles.root");
    TFile *sigma1 = new TFile("./systematyki/pim/real/analysisPim_1sigma_wires_Buffer10_NoIsGoodEvent_nTracksGT5_-130VertexZ-110_maxDistTo0XYis5_notMdcEdge_noDoubleHits_vertexZ1mmTracksMix_WireDistanceGT4NoSharedMetaAllLayers_beamTiltCorr_AllOwnFiles.root");
    TFile *sigma3 = new TFile("./systematyki/pim/real/analysisPim_3sigma_wires_Buffer10_NoIsGoodEvent_nTracksGT5_-130VertexZ-110_maxDistTo0XYis5_notMdcEdge_noDoubleHits_vertexZ1mmTracksMix_WireDistanceGT4NoSharedMetaAllLayers_beamTiltCorr_AllOwnFiles.root");
    TFile *lowVertexZDown = new TFile("./systematyki/pim/real/analysisPim_2sigma_wires_Buffer10_NoIsGoodEvent_nTracksGT5_-140VertexZ-110_maxDistTo0XYis5_notMdcEdge_noDoubleHits_vertexZ1mmTracksMix_WireDistanceGT4NoSharedMetaAllLayers_beamTiltCorr_AllOwnFiles.root");
    TFile *lowVertexZUp = new TFile("./systematyki/pim/real/analysisPim_2sigma_wires_Buffer10_NoIsGoodEvent_nTracksGT5_-120VertexZ-110_maxDistTo0XYis5_notMdcEdge_noDoubleHits_vertexZ1mmTracksMix_WireDistanceGT4NoSharedMetaAllLayers_beamTiltCorr_AllOwnFiles.root");
    TFile *highVertexZDown = new TFile("./systematyki/pim/real/analysisPim_2sigma_wires_Buffer10_NoIsGoodEvent_nTracksGT5_-130VertexZ-120_maxDistTo0XYis5_notMdcEdge_noDoubleHits_vertexZ1mmTracksMix_WireDistanceGT4NoSharedMetaAllLayers_beamTiltCorr_AllOwnFiles.root");
    TFile *highVertexZUp = new TFile("./systematyki/pim/real/analysisPim_2sigma_wires_Buffer10_NoIsGoodEvent_nTracksGT5_-130VertexZ-100_maxDistTo0XYis5_notMdcEdge_noDoubleHits_vertexZ1mmTracksMix_WireDistanceGT4NoSharedMetaAllLayers_beamTiltCorr_AllOwnFiles.root");
    TFile *radiusDown = new TFile("./systematyki/pim/real/analysisPim_2sigma_wires_Buffer10_NoIsGoodEvent_nTracksGT5_-130VertexZ-110_maxDistTo0XYis4.5_notMdcEdge_noDoubleHits_vertexZ1mmTracksMix_WireDistanceGT4NoSharedMetaAllLayers_beamTiltCorr_AllOwnFiles.root");
    TFile *radiusUp = new TFile("./systematyki/pim/real/analysisPim_2sigma_wires_Buffer10_NoIsGoodEvent_nTracksGT5_-130VertexZ-110_maxDistTo0XYis5.5_notMdcEdge_noDoubleHits_vertexZ1mmTracksMix_WireDistanceGT4NoSharedMetaAllLayers_beamTiltCorr_AllOwnFiles.root");
    TFile *wireDistanceDown = new TFile("./systematyki/pim/real/analysisPim_2sigma_wires_Buffer10_NoIsGoodEvent_nTracksGT5_-130VertexZ-110_maxDistTo0XYis5_notMdcEdge_noDoubleHits_vertexZ1mmTracksMix_WireDistanceGT3NoSharedMetaAllLayers_beamTiltCorr_AllOwnFiles.root");
    TFile *wireDistanceUp = new TFile("./systematyki/pim/real/analysisPim_2sigma_wires_Buffer10_NoIsGoodEvent_nTracksGT5_-130VertexZ-110_maxDistTo0XYis5_notMdcEdge_noDoubleHits_vertexZ1mmTracksMix_WireDistanceGT5NoSharedMetaAllLayers_beamTiltCorr_AllOwnFiles.root");
    //############################## pi+ experimental data files for systematic studies ###########################//
	// TFile *defaultFile = new TFile("./jobs/wires/analysisPip_2sigma_Buffer10_nTracksGT5_-130VertexZ-110_maxDistTo0XYis5_VertexZ1mmChargedTracksMix_WireDistanceGT4NoSharedMetaAllLayers_ownFiles.root");
    // TFile *sigma1 = new TFile("./systematyki/pip/real/analysisPip_1sigma_Buffer10_nTracksGT5_-130VertexZ-110_maxDistTo0XYis5_VertexZ1mmChargedTracksMix_WireDistanceGT4NoSharedMetaAllLayers_AllOwnFiles.root");
    // TFile *sigma3 = new TFile("./systematyki/pip/real/analysisPip_3sigma_Buffer10_nTracksGT5_-130VertexZ-110_maxDistTo0XYis5_VertexZ1mmChargedTracksMix_WireDistanceGT4NoSharedMetaAllLayers_AllOwnFiles.root");
    // TFile *lowVertexZDown = new TFile("./systematyki/pip/real/analysisPip_2sigma_Buffer10_nTracksGT5_-140VertexZ-110_maxDistTo0XYis5_VertexZ1mmChargedTracksMix_WireDistanceGT4NoSharedMetaAllLayers_AllOwnFiles.root");
    // TFile *lowVertexZUp = new TFile("./systematyki/pip/real/analysisPip_2sigma_Buffer10_nTracksGT5_-120VertexZ-110_maxDistTo0XYis5_VertexZ1mmChargedTracksMix_WireDistanceGT4NoSharedMetaAllLayers_AllOwnFiles.root");
    // TFile *highVertexZDown = new TFile("./systematyki/pip/real/analysisPip_2sigma_Buffer10_nTracksGT5_-130VertexZ-120_maxDistTo0XYis5_VertexZ1mmChargedTracksMix_WireDistanceGT4NoSharedMetaAllLayers_AllOwnFiles.root");
    // TFile *highVertexZUp = new TFile("./systematyki/pip/real/analysisPip_2sigma_Buffer10_nTracksGT5_-130VertexZ-100_maxDistTo0XYis5_VertexZ1mmChargedTracksMix_WireDistanceGT4NoSharedMetaAllLayers_AllOwnFiles.root");
    // TFile *radiusDown = new TFile("./systematyki/pip/real/analysisPip_2sigma_Buffer10_nTracksGT5_-130VertexZ-110_maxDistTo0XYis4.5_VertexZ1mmChargedTracksMix_WireDistanceGT4NoSharedMetaAllLayers_AllOwnFiles.root");
    // TFile *radiusUp = new TFile("./systematyki/pip/real/analysisPip_2sigma_Buffer10_nTracksGT5_-130VertexZ-110_maxDistTo0XYis5.5_VertexZ1mmChargedTracksMix_WireDistanceGT4NoSharedMetaAllLayers_AllOwnFiles.root");
    // TFile *wireDistanceDown = new TFile("./systematyki/pip/real/analysisPip_2sigma_Buffer10_nTracksGT5_-130VertexZ-110_maxDistTo0XYis5_VertexZ1mmChargedTracksMix_WireDistanceGT3NoSharedMetaAllLayers_AllOwnFiles.root");
    // TFile *wireDistanceUp = new TFile("./systematyki/pip/real/analysisPip_2sigma_Buffer10_nTracksGT5_-130VertexZ-110_maxDistTo0XYis5_VertexZ1mmChargedTracksMix_WireDistanceGT5NoSharedMetaAllLayers_AllOwnFiles.root");
    //############################## pi- simulated data files for systematic studies ###########################//
	// TFile *defaultFile = new TFile("./jobs/smash/analysisSmashPim_2sigma_Buffer20_NoIsGoodEvent_nTracksGT5_-130VertexZ-110_maxDistTo0XYis5_VertexZ1mmChargedTracksMix_wireDistanceGT4NoSharedMetaAllLayers_AllOwnFiles.root");
    // TFile *sigma1 = new TFile("./systematyki/pim/sim/analysisSmashPim_1sigma_Buffer20_NoIsGoodEvent_nTracksGT5_-130VertexZ-110_maxDistTo0XYis5_VertexZ1mmChargedTracksMix_wireDistanceGT4NoSharedMetaAllLayers_AllOwnFiles.root");
    // TFile *sigma3 = new TFile("./systematyki/pim/sim/analysisSmashPim_3sigma_Buffer20_NoIsGoodEvent_nTracksGT5_-130VertexZ-110_maxDistTo0XYis5_VertexZ1mmChargedTracksMix_wireDistanceGT4NoSharedMetaAllLayers_AllOwnFiles.root");
    // TFile *lowVertexZDown = new TFile("./systematyki/pim/sim/analysisSmashPim_2sigma_Buffer20_NoIsGoodEvent_nTracksGT5_-140VertexZ-110_maxDistTo0XYis5_VertexZ1mmChargedTracksMix_wireDistanceGT4NoSharedMetaAllLayers_AllOwnFiles.root");
    // TFile *lowVertexZUp = new TFile("./systematyki/pim/sim/analysisSmashPim_2sigma_Buffer20_NoIsGoodEvent_nTracksGT5_-120VertexZ-110_maxDistTo0XYis5_VertexZ1mmChargedTracksMix_wireDistanceGT4NoSharedMetaAllLayers_AllOwnFiles.root");
    // TFile *highVertexZDown = new TFile("./systematyki/pim/sim/analysisSmashPim_2sigma_Buffer20_NoIsGoodEvent_nTracksGT5_-130VertexZ-120_maxDistTo0XYis5_VertexZ1mmChargedTracksMix_wireDistanceGT4NoSharedMetaAllLayers_AllOwnFiles.root");
    // TFile *highVertexZUp = new TFile("./systematyki/pim/sim/analysisSmashPim_2sigma_Buffer20_NoIsGoodEvent_nTracksGT5_-130VertexZ-100_maxDistTo0XYis5_VertexZ1mmChargedTracksMix_wireDistanceGT4NoSharedMetaAllLayers_AllOwnFiles.root");
    // TFile *radiusDown = new TFile("./systematyki/pim/sim/analysisSmashPim_2sigma_Buffer20_NoIsGoodEvent_nTracksGT5_-130VertexZ-110_maxDistTo0XYis4.5_VertexZ1mmChargedTracksMix_wireDistanceGT4NoSharedMetaAllLayers_AllOwnFiles.root");
    // TFile *radiusUp = new TFile("./systematyki/pim/sim/analysisSmashPim_2sigma_Buffer20_NoIsGoodEvent_nTracksGT5_-130VertexZ-110_maxDistTo0XYis5.5_VertexZ1mmChargedTracksMix_wireDistanceGT4NoSharedMetaAllLayers_AllOwnFiles.root");
    // TFile *wireDistanceDown = new TFile("./systematyki/pim/sim/analysisSmashPim_2sigma_Buffer20_NoIsGoodEvent_nTracksGT5_-130VertexZ-110_maxDistTo0XYis5_VertexZ1mmChargedTracksMix_wireDistanceGT3NoSharedMetaAllLayers_AllOwnFiles.root");
    // TFile *wireDistanceUp = new TFile("./systematyki/pim/sim/analysisSmashPim_2sigma_Buffer20_NoIsGoodEvent_nTracksGT5_-130VertexZ-110_maxDistTo0XYis5_VertexZ1mmChargedTracksMix_wireDistanceGT5NoSharedMetaAllLayers_AllOwnFiles.root");
    //############################## pi+ simulated data files for systematic studies ###########################//
	// TFile *defaultFile = new TFile("./jobs/smash/analysisSmashPip_2sigma_Buffer20_NoIsGoodEvent_nTracksGT5_-130VertexZ-110_maxDistTo0XYis5_VertexZ1mmChargedTracksMix_WireDistanceGT4NoSharedMetaAllLayers_AllOwnFiles.root");
    // TFile *sigma1 = new TFile("./systematyki/pip/sim/analysisSmashPip_1sigma_Buffer20_NoIsGoodEvent_nTracksGT5_-130VertexZ-110_maxDistTo0XYis5_VertexZ1mmChargedTracksMix_WireDistanceGT4NoSharedMetaAllLayers_AllOwnFiles.root");
    // TFile *sigma3 = new TFile("./systematyki/pip/sim/analysisSmashPip_3sigma_Buffer20_NoIsGoodEvent_nTracksGT5_-130VertexZ-110_maxDistTo0XYis5_VertexZ1mmChargedTracksMix_WireDistanceGT4NoSharedMetaAllLayers_AllOwnFiles.root");
    // TFile *lowVertexZDown = new TFile("./systematyki/pip/sim/analysisSmashPip_2sigma_Buffer20_NoIsGoodEvent_nTracksGT5_-140VertexZ-110_maxDistTo0XYis5_VertexZ1mmChargedTracksMix_WireDistanceGT4NoSharedMetaAllLayers_AllOwnFiles.root");
    // TFile *lowVertexZUp = new TFile("./systematyki/pip/sim/analysisSmashPip_2sigma_Buffer20_NoIsGoodEvent_nTracksGT5_-120VertexZ-110_maxDistTo0XYis5_VertexZ1mmChargedTracksMix_WireDistanceGT4NoSharedMetaAllLayers_AllOwnFiles.root");
    // TFile *highVertexZDown = new TFile("./systematyki/pip/sim/analysisSmashPip_2sigma_Buffer20_NoIsGoodEvent_nTracksGT5_-130VertexZ-120_maxDistTo0XYis5_VertexZ1mmChargedTracksMix_WireDistanceGT4NoSharedMetaAllLayers_AllOwnFiles.root");
    // TFile *highVertexZUp = new TFile("./systematyki/pip/sim/analysisSmashPip_2sigma_Buffer20_NoIsGoodEvent_nTracksGT5_-130VertexZ-100_maxDistTo0XYis5_VertexZ1mmChargedTracksMix_WireDistanceGT4NoSharedMetaAllLayers_AllOwnFiles.root");
    // TFile *radiusDown = new TFile("./systematyki/pip/sim/analysisSmashPip_2sigma_Buffer20_NoIsGoodEvent_nTracksGT5_-130VertexZ-110_maxDistTo0XYis4.5_VertexZ1mmChargedTracksMix_WireDistanceGT4NoSharedMetaAllLayers_AllOwnFiles.root");
    // TFile *radiusUp = new TFile("./systematyki/pip/sim/analysisSmashPip_2sigma_Buffer20_NoIsGoodEvent_nTracksGT5_-130VertexZ-110_maxDistTo0XYis5.5_VertexZ1mmChargedTracksMix_WireDistanceGT4NoSharedMetaAllLayers_AllOwnFiles.root");
    // TFile *wireDistanceDown = new TFile("./systematyki/pip/sim/analysisSmashPip_2sigma_Buffer20_NoIsGoodEvent_nTracksGT5_-130VertexZ-110_maxDistTo0XYis5_VertexZ1mmChargedTracksMix_WireDistanceGT3NoSharedMetaAllLayers_AllOwnFiles.root");
    // TFile *wireDistanceUp = new TFile("./systematyki/pip/sim/analysisSmashPip_2sigma_Buffer20_NoIsGoodEvent_nTracksGT5_-130VertexZ-110_maxDistTo0XYis5_VertexZ1mmChargedTracksMix_WireDistanceGT5NoSharedMetaAllLayers_AllOwnFiles.root");

    vector<TFile*> files = {sigma1, sigma3, lowVertexZDown, lowVertexZUp, highVertexZDown, highVertexZUp, radiusDown, radiusUp, wireDistanceDown, wireDistanceUp};
    vector<const char*> cfNames = {"sigma1", "sigma3", "lowVertexZDown", "lowVertexZUp", "highVertexZDown", "highVertexZUp", "radiusDown", "radiusUp", "wireDistanceDown", "wireDistanceUp"};
    vector<TH1D*> variedSig;
    vector<TH1D*> variedBckg;
    vector<TH1D*> variedCF;

	TH1D *sigExp = new TH1D("signal","signal",1500,0,1500);
	TH1D *bckgExp = new TH1D("background","background",1500,0,1500);
	sigExp->Sumw2(true);
	bckgExp->Sumw2(true);
    bool isPim = false, isPip = false, isSim = false;

	char SigName[20];
	char BckgName[20];
    for(int i=1; i<10; i++)
	{
        for(int j=1; j<10; j++)
		{	
			if(std::string(defaultFile->GetName()).find("Pim")!=string::npos || std::string(defaultFile->GetName()).find("pim")!=string::npos)
			{
				sprintf(SigName, "PimSig_%d%d",i,j);
				sprintf(BckgName, "PimBckg_%d%d",i,j);
                isPim = true;
			}
			else if(std::string(defaultFile->GetName()).find("Pip")!=string::npos || std::string(defaultFile->GetName()).find("pip")!=string::npos)
			{
				sprintf(SigName, "PipSig_%d%d",i,j);
				sprintf(BckgName, "PipBckg_%d%d",i,j);
                isPip = true;
			}
			else if(std::string(defaultFile->GetName()).find("Proton")!=string::npos || std::string(defaultFile->GetName()).find("proton")!=string::npos)
			{
				sprintf(SigName, "ProtonSig_%d%d",i,j);
				sprintf(BckgName, "ProtonBckg_%d%d",i,j);
			}
			else
			{
				sprintf(SigName, "PimSig_%d%d",i,j);
				sprintf(BckgName, "PimBckg_%d%d",i,j);	
			}
            if(std::string(defaultFile->GetName()).find("smash")!=string::npos || std::string(defaultFile->GetName()).find("Smash")!=string::npos)
            {
                isSim = true;
            }

			TH1D* tempSigExp = (TH1D*)defaultFile->Get(SigName);
			TH1D* tempBckgExp = (TH1D*)defaultFile->Get(BckgName);
			
			if(tempSigExp)
			{
				sigExp->Add(tempSigExp);
				bckgExp->Add(tempBckgExp);
			}
		}
    }
	sigExp->Rebin(15);
	bckgExp->Rebin(15);
	
	TH1D *defaultCF = new TH1D(*sigExp);
	defaultCF->SetNameTitle("Exp", "");
	defaultCF->GetXaxis()->SetTitle("q_{inv} (MeV/c)");
	defaultCF->GetYaxis()->SetTitle("CF");

	defaultCF->Divide(bckgExp);

    int cnt=0;
	double average=0;	
    if(isPim)
    {
        for(int i=defaultCF->FindBin(250); i<=defaultCF->FindBin(300); i++)//for experimental data and SMASH
        {
            cnt++;
            average+=defaultCF->GetBinContent(i);
        }
        average/=cnt;
        defaultCF->Scale(1/average);
    }
    else if(isPip)
    {
        for(int i=defaultCF->FindBin(150); i<=defaultCF->FindBin(250); i++)//for experimental data and SMASH
        {
            cnt++;
            average+=defaultCF->GetBinContent(i);
        }
        average/=cnt;
        defaultCF->Scale(1/average);
    }

    //################################# cfs for systematic studies ###########################

    char cfName[50];
    for(int f=0; f<files.size(); f++)
    {
        sprintf(cfName,"%sSig", cfNames.at(f));
        variedSig.push_back(new TH1D(cfName,cfName,1500,0,1500));
        sprintf(cfName,"%sBckg", cfNames.at(f));
        variedBckg.push_back(new TH1D(cfName,cfName,1500,0,1500));
        
        variedSig.back()->Sumw2();
        variedBckg.back()->Sumw2();
        for(int i=1; i<10; i++)
	    {
            for(int j=1; j<10; j++)
		    {	
                if(std::string(files.at(f)->GetName()).find("Pim")!=string::npos || std::string(files.at(f)->GetName()).find("pim")!=string::npos)
                {
                    sprintf(SigName, "PimSig_%d%d",i,j);
                    sprintf(BckgName, "PimBckg_%d%d",i,j);
                }
                else if(std::string(files.at(f)->GetName()).find("Pip")!=string::npos || std::string(files.at(f)->GetName()).find("pip")!=string::npos)
                {
                    sprintf(SigName, "PipSig_%d%d",i,j);
                    sprintf(BckgName, "PipBckg_%d%d",i,j);
                }
                else if(std::string(files.at(f)->GetName()).find("Proton")!=string::npos || std::string(files.at(f)->GetName()).find("proton")!=string::npos)
                {
                    sprintf(SigName, "ProtonSig_%d%d",i,j);
                    sprintf(BckgName, "ProtonBckg_%d%d",i,j);
                }
                else
                {
                    sprintf(SigName, "PimSig_%d%d",i,j);
                    sprintf(BckgName, "PimBckg_%d%d",i,j);	
                }
                TH1D* tempSigExp = (TH1D*)files.at(f)->Get(SigName);
                TH1D* tempBckgExp = (TH1D*)files.at(f)->Get(BckgName);
                
                if(tempSigExp)
                {
                    variedSig.at(f)->Add(tempSigExp);
                    variedBckg.at(f)->Add(tempBckgExp);
                }
		    }
        }
        variedSig.at(f)->Rebin(15);
        variedBckg.at(f)->Rebin(15);
        variedCF.push_back(new TH1D(*variedSig.at(f)));
        variedCF.at(f)->Divide(variedBckg.at(f));
        double averageVar = 0;
        int cntVar = 0;
        /*
        for(int i=variedCF.at(f)->FindBin(250); i<=variedCF.at(f)->FindBin(350); i++)
        {
            averageVar += variedCF.at(f)->GetBinContent(i);
            cntVar++;
        }
        averageVar /= cntVar;
        variedCF.at(f)->Scale(1/averageVar);
        */
        if(isPim)
        {
            for(int i=variedCF.at(f)->FindBin(250); i<=variedCF.at(f)->FindBin(300); i++)//for experimental data and SMASH
            {
                cntVar++;
                averageVar+=variedCF.at(f)->GetBinContent(i);
            }
            averageVar/=cntVar;
            variedCF.at(f)->Scale(1/averageVar);
        }
        else if(isPip)
        {
            for(int i=variedCF.at(f)->FindBin(150); i<=variedCF.at(f)->FindBin(250); i++)//for experimental data and SMASH
            {
                cntVar++;
                averageVar+=variedCF.at(f)->GetBinContent(i);
            }
            averageVar/=cntVar;
            variedCF.at(f)->Scale(1/averageVar);
        }
    }



    //######################### calculate vector with systematic uncertainties #######################

    vector<vector<double>> differences(files.size());
    vector<double> errors;
    for(int f=0; f<files.size(); f++)
    {
        for(int i=1; i<=defaultCF->GetNbinsX(); i++)
        {
            double difference = defaultCF->GetBinContent(i) - variedCF.at(f)->GetBinContent(i);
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

            if(variedCF[f]->GetBinContent(i+1) == 0)
                zeroBins++;
        }

        cout << cfNames[f]
            << " | RMS = " << sqrt(sum2/differences[f].size())
            << " | max diff = " << maxDiff
            << " | max bin = " << maxBin
            << " | zero bins = " << zeroBins
            << endl;
    }





    TH1D* sysHist = (TH1D*)defaultCF->Clone("sysHist");
    sysHist->Reset();

    for(int i = 1; i <= sysHist->GetNbinsX(); i++)
    {
      sysHist->SetBinContent(i, errors[i-1]);
    }


    TCanvas* c1 = new TCanvas("c1", "Correlation function", 1000, 1000);
    c1->cd();
    defaultCF->SetMarkerStyle(20);
    defaultCF->SetMarkerSize(0.8);
    defaultCF->SetMarkerColor(kBlack);
    defaultCF->SetLineColor(kBlack);
    c1->SetLeftMargin(0.12);
    if(isPim && !isSim)
    {
        defaultCF->GetXaxis()->SetRangeUser(0, 400);
        defaultCF->GetYaxis()->SetRangeUser(0.7, 1.4);
    }
    else if(isPim && isSim)
    {
        defaultCF->GetXaxis()->SetRangeUser(0, 400);
        defaultCF->GetYaxis()->SetRangeUser(0.5, 1.7);
    }
    else if(isPip && !isSim)
    {
        defaultCF->GetXaxis()->SetRangeUser(0, 400);
        defaultCF->GetYaxis()->SetRangeUser(0.8, 1.2);
    }
    else if(isPip && isSim)
    {
        defaultCF->GetXaxis()->SetRangeUser(0, 400);
        defaultCF->GetYaxis()->SetRangeUser(0.5, 1.5);
    }
    else
    {
        defaultCF->GetXaxis()->SetRangeUser(0, 400);
        defaultCF->GetYaxis()->SetRangeUser(0.6, 1.6);
    }
    defaultCF->GetXaxis()->SetTitle("q_{inv} (MeV/c)");
    defaultCF->GetYaxis()->SetTitle("CF");

    defaultCF->Draw("E1");

    // Systematic uncertainty boxes
    for(int i = 1; i <= defaultCF->GetNbinsX(); i++)
    {
        double x = defaultCF->GetBinCenter(i);
        double y = defaultCF->GetBinContent(i);
        double ex = defaultCF->GetBinWidth(i) / 2.5;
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
    else if(isPip && !isSim)
    {
        t->SetX1(250);
        t->SetX2(400);
        t->SetY1(1.05);
        t->SetY2(1.15);
    }
    else if(isPip && isSim)
    {
        t->SetX1(200);
        t->SetX2(350);
        t->SetY1(1.1);
        t->SetY2(1.3);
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

    defaultCF->Draw("E1 SAME");
    t->Draw("same");
	line->Draw();
    char fileName[100];
    if(isPim && !isSim)
        sprintf(fileName, "./randomShit/correlation_with_systematics_pim.pdf");
    else if(isPip && !isSim)
        sprintf(fileName, "./randomShit/correlation_with_systematics_pip.pdf");
    else if(isPim && isSim)
        sprintf(fileName, "./randomShit/correlation_with_systematics_pim_sim.pdf");
    else if(isPip && isSim)
        sprintf(fileName, "./randomShit/correlation_with_systematics_pip_sim.pdf");
    else
        sprintf(fileName, "./randomShit/correlation_with_systematics.pdf");
    c1->SaveAs(fileName);
    

   // c1->SaveAs("correlation_with_systematics.png");
    TCanvas *cVar = new TCanvas("cVar", "Systematic variations", 1000, 800);
    defaultCF->SetMarkerStyle(20);
    defaultCF->SetMarkerColor(kBlack);
    defaultCF->Draw("E1");

    int colors[] = {kRed, kRed+2, kBlue, kBlue+2, kGreen+2, kGreen+3, kMagenta, kMagenta+2, kOrange+8, kOrange+4};

    TLegend *legend = new TLegend(0.60, 0.60, 0.89, 0.89);
    for(int f = 0; f < variedCF.size(); f++)
    {
        variedCF[f]->SetLineColor(colors[f]);
        variedCF[f]->SetLineWidth(2);
        variedCF[f]->Draw("HIST SAME");
        legend->AddEntry(variedCF[f], cfNames[f], "lp");
    }

    defaultCF->Draw("H SAME");
    legend->SetFillStyle(0);
    legend->Draw();  


    //######################### perform fitting with systematic uncertainties #######################
    TH1D* cfFit = (TH1D*)defaultCF->Clone("cfFit");

    for(int i = 1; i <= cfFit->GetNbinsX(); i++)
    {
        double stat = defaultCF->GetBinError(i);
        double sys = sysHist->GetBinContent(i);

        double total = TMath::Sqrt(stat*stat + sys*sys);

        cfFit->SetBinError(i, total);
    }



    //######################### FITTING #########################

    double fitMin;
    double fitMax;
    if(isPim)
    {
        fitMin = 50.0;
        fitMax = 300.0;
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

    defaultCF->Draw("E1");
    for(int i = 1; i <= defaultCF->GetNbinsX(); i++)
    {
        double x = defaultCF->GetBinCenter(i);
        double y = defaultCF->GetBinContent(i);
        double ex = defaultCF->GetBinWidth(i) / 2.5;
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
    defaultCF->Draw("E1 SAME");

    fitGauss->Draw("same");
    fitGaussQuad->Draw("same");
//    fitExp->Draw("same");
//    fitExpQuad->Draw("same");
    TLegend *legendFit = new TLegend(0.60, 0.60, 0.89, 0.89);
    legendFit->SetFillColor(0);
    legendFit->SetFillStyle(0); 
    legendFit->SetBorderSize(0);
    legendFit->AddEntry(fitGauss, "Gaussian Bowler-Sinyukov", "l");
    legendFit->AddEntry(fitGaussQuad, "Gaussian + quadratic background", "l");
//    legendFit->AddEntry(fitExp, "Exponential Bowler-Sinyukov", "l");
//    legendFit->AddEntry(fitExpQuad, "Exponential + quadratic background", "l");
 
    legendFit->SetX1(0.50);
    legendFit->SetX2(0.89);
    legendFit->SetY1(0.20);
    legendFit->SetY2(0.39);
    
    t->Draw("same");
    legendFit->Draw();


    if(isPim)
        sprintf(fileName, "./randomShit/correlation_with_systematics_fit_pim.pdf");
    else if(isPip)
        sprintf(fileName, "./randomShit/correlation_with_systematics_fit_pip.pdf");

    if(!isSim)
        cFit->SaveAs(fileName);

    return 0;
}