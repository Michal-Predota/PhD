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

int analyze2D()
{
	gStyle->SetOptStat(0);	
    using namespace std;   

	TFile* f = new TFile("./jobs/wires/analysisPim_2sigma_wires_Buffer10_NoIsGoodEvent_nTracksGT5_-130VertexZ-110_maxDistTo0XYis5_notMdcEdge_noDoubleHits_vertexZ1mmTracksMix_WireDistanceGT4NoSharedMetaAllLayers_beamTiltCorr_AllOwnFiles.root","read");
    
	TH2D *sigExp = new TH2D("signal","signal;q_{Long} (MeV/c);q_{transverse}(MeV/c)",1000,0,1000,500,0,1000);
	TH2D *bckgExp = new TH2D("background","background;q_{Long} (MeV/c);q_{transverse}(MeV/c)",1000,0,1000,500,0,1000);
	char SigName[20];
	char BckgName[20];
	sigExp->Sumw2(true);
	bckgExp->Sumw2(true);
    for(int i=1; i<10; i++)
	{
		sprintf(SigName, "sigExpKtBin%d", i);
		sprintf(BckgName, "BckgExpKtBin%d", i);
		for(int j=1; j<10; j++)
		{	
			if(std::string(f->GetName()).find("Pim")!=string::npos || std::string(f->GetName()).find("pim")!=string::npos)
			{
				sprintf(SigName, "PimSig2D_%d%d",i,j);
				sprintf(BckgName, "PimBckg2D_%d%d",i,j);
			}
			else if(std::string(f->GetName()).find("Pip")!=string::npos || std::string(f->GetName()).find("pip")!=string::npos)
			{
				sprintf(SigName, "PipSig2D_%d%d",i,j);
				sprintf(BckgName, "PipBckg2D_%d%d",i,j);
			}
			else if(std::string(f->GetName()).find("Proton")!=string::npos || std::string(f->GetName()).find("proton")!=string::npos)
			{
				sprintf(SigName, "ProtonSig2D_%d%d",i,j);
				sprintf(BckgName, "ProtonBckg2D_%d%d",i,j);
			}
			else
			{
				sprintf(SigName, "PimSig2D_%d%d",i,j);
				sprintf(BckgName, "PimBckg2D_%d%d",i,j);	
			}
			TH2D* tempSigExp = (TH2D*)f->Get(SigName);
			TH2D* tempBckgExp = (TH2D*)f->Get(BckgName);
			
			if(tempSigExp && tempBckgExp)
			{
				
				sigExp->Add(tempSigExp);
				bckgExp->Add(tempBckgExp);
				
			}
			delete tempSigExp;
			delete tempBckgExp;	
		}
	}


    sigExp->Rebin2D(10, 10);
    bckgExp->Rebin2D(10, 10);
    TCanvas *c1 = new TCanvas("c1","c1",800,800);
    c1->SetLeftMargin(0.15);
    c1->cd();
    sigExp->DrawCopy("colz");

    TCanvas *c2 = new TCanvas("c2","c2",800,800);
    c2->SetLeftMargin(0.15);
    c2->cd();
    bckgExp->DrawCopy("colz");

    TCanvas *c3 = new TCanvas("c3","c3",800,800);
    c3->SetLeftMargin(0.15);
    c3->cd();
	sigExp->Scale(bckgExp->GetEntries());
	bckgExp->Scale(sigExp->GetEntries());
    sigExp->SetTitle("CF");
    sigExp->Divide(bckgExp);
	sigExp->SetMaximum(2);
    sigExp->Draw("colz");



    TH2D *sigExpEvsQL = new TH2D("signalEvsQL","signalEvsQL;q_{Long} (MeV/c);#Delta E(MeV)",1000,0,1000,500,0,500);
	TH2D *bckgExpEvsQL = new TH2D("backgroundEvsQL","backgroundEvsQL;q_{Long} (MeV/c);#Delta E(MeV)",1000,0,1000,500,0,500);
	sigExpEvsQL->Sumw2(true);
	bckgExpEvsQL->Sumw2(true);
    for(int i=1; i<10; i++)
	{
		for(int j=1; j<10; j++)
		{	
			if(std::string(f->GetName()).find("Pim")!=string::npos || std::string(f->GetName()).find("pim")!=string::npos)
			{
				sprintf(SigName, "PimSigEvsQL_%d%d",i,j);
				sprintf(BckgName, "PimBckgEvsQL_%d%d",i,j);
			}
			else if(std::string(f->GetName()).find("Pip")!=string::npos || std::string(f->GetName()).find("pip")!=string::npos)
			{
				sprintf(SigName, "PipSigEvsQL_%d%d",i,j);
				sprintf(BckgName, "PipBckgEvsQL_%d%d",i,j);
			}
			else if(std::string(f->GetName()).find("Proton")!=string::npos || std::string(f->GetName()).find("proton")!=string::npos)
			{
				sprintf(SigName, "ProtonSigEvsQL_%d%d",i,j);
				sprintf(BckgName, "ProtonBckgEvsQL_%d%d",i,j);
			}
			else
			{
				sprintf(SigName, "PimSigEvsQL_%d%d",i,j);
				sprintf(BckgName, "PimBckgEvsQL_%d%d",i,j);	
			}
			TH2D* tempSigExp = (TH2D*)f->Get(SigName);
			TH2D* tempBckgExp = (TH2D*)f->Get(BckgName);
			
			if(tempSigExp && tempBckgExp)
			{
				
				sigExpEvsQL->Add(tempSigExp);
				bckgExpEvsQL->Add(tempBckgExp);
				
			}
			delete tempSigExp;
			delete tempBckgExp;
		}
	}

	sigExpEvsQL->Rebin2D(10, 10);
	bckgExpEvsQL->Rebin2D(10, 10);

    TCanvas *c4 = new TCanvas("c4","c4",800,800);
    c4->SetLeftMargin(0.15);
    c4->cd();
    sigExpEvsQL->DrawCopy("colz");

    TCanvas *c5 = new TCanvas("c5","c5",800,800);
    c5->SetLeftMargin(0.15);
    c5->cd();
    bckgExpEvsQL->DrawCopy("colz");

    TCanvas *c6 = new TCanvas("c6","c6",800,800);
    c6->SetLeftMargin(0.15);
    c6->cd();
	sigExpEvsQL->Scale(bckgExpEvsQL->GetEntries());
	bckgExpEvsQL->Scale(sigExpEvsQL->GetEntries());
    sigExpEvsQL->SetTitle("CF");
    sigExpEvsQL->Divide(bckgExpEvsQL);
	sigExpEvsQL->SetMaximum(2);
    sigExpEvsQL->Draw("colz");



    TH2D *sigExpOS = new TH2D("signalOS","signalOS;q_{out} (MeV/c);q_{side} (MeV/c)",1000,0,1000,1000,0,1000);
	TH2D *bckgExpOS = new TH2D("backgroundOS","backgroundOS;q_{out} (MeV/c);q_{side} (MeV/c)",1000,0,1000,1000,0,1000);
	sigExpOS->Sumw2(true);
	bckgExpOS->Sumw2(true);
    for(int i=1; i<10; i++)
	{
		for(int j=1; j<10; j++)
		{	
			if(std::string(f->GetName()).find("Pim")!=string::npos || std::string(f->GetName()).find("pim")!=string::npos)
			{
				sprintf(SigName, "PimSigOS_%d%d",i,j);
				sprintf(BckgName, "PimBckgOS_%d%d",i,j);
			}
			else if(std::string(f->GetName()).find("Pip")!=string::npos || std::string(f->GetName()).find("pip")!=string::npos)
			{
				sprintf(SigName, "PipSigOS_%d%d",i,j);
				sprintf(BckgName, "PipBckgOS_%d%d",i,j);
			}
			else if(std::string(f->GetName()).find("Proton")!=string::npos || std::string(f->GetName()).find("proton")!=string::npos)
			{
				sprintf(SigName, "ProtonSigOS_%d%d",i,j);
				sprintf(BckgName, "ProtonBckgOS_%d%d",i,j);
			}
			else
			{
				sprintf(SigName, "PimSigOS_%d%d",i,j);
				sprintf(BckgName, "PimBckgOS_%d%d",i,j);	
			}
			TH2D* tempSigExp = (TH2D*)f->Get(SigName);
			TH2D* tempBckgExp = (TH2D*)f->Get(BckgName);
			
			if(tempSigExp && tempBckgExp)
			{
				
				sigExpOS->Add(tempSigExp);
				bckgExpOS->Add(tempBckgExp);
				
			}
			delete tempSigExp;
			delete tempBckgExp;
		}
	}

	sigExpOS->Rebin2D(10, 10);
	bckgExpOS->Rebin2D(10, 10);

    TCanvas *c7= new TCanvas("c7","c7",800,800);
    c7->SetLeftMargin(0.15);
    c7->cd();
    sigExpOS->DrawCopy("colz");

    TCanvas *c8 = new TCanvas("c8","c8",800,800);
    c8->SetLeftMargin(0.15);
    c8->cd();
    bckgExpOS->DrawCopy("colz");

    TCanvas *c9 = new TCanvas("c9","c9",800,800);
    c9->SetLeftMargin(0.15);
    c9->cd();
    sigExpOS->Scale(bckgExpOS->GetEntries());
    bckgExpOS->Scale(sigExpOS->GetEntries());
    sigExpOS->SetTitle("CF");
    sigExpOS->Divide(bckgExpOS);
    sigExpOS->SetMaximum(2);
    sigExpOS->Draw("colz");


    return 0;
}