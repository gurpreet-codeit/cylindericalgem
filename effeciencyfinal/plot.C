void plot(){
ifstream infile1("colleff.txt");

double v1,c,errc;
vector<double> Vv1,Vc,Verrc;

while(infile1>>v1>>c>>errc){
Vv1.push_back(v1);
Vc.push_back(c);
Verrc.push_back(errc);
}

int n = Vv1.size();

TGraphErrors* gr = new TGraphErrors(n,&Vv1[0],&Vc[0],0,&Verrc[0]);

 gr->SetMarkerStyle(20);
  gr->SetMarkerColor(kBlue);
gr->SetLineColor(kBlue);
  gr->SetTitle("Variation of foil efficiencies with voltage;Voltage (THGEM) (V) ------>;Efficiency fraction ------>");
  
   //TCanvas* d = new TCanvas("d", "", 800, 600);
  //d->SetGrid();
  gr->Draw("APL");                                    
  
  gr->GetYaxis()->SetRangeUser(0.7, 1.01);
  gPad->SetGrid();


ifstream infile2("exeff.txt");

double v2,e,erre;
vector<double> Vv2,Ve,Verre;

while(infile2>>v2>>e>>erre){
Vv2.push_back(v2);
Ve.push_back(e);
Verre.push_back(erre);
}

int n2 = Vv2.size();

TGraphErrors* gr2 = new TGraphErrors(n2,&Vv2[0],&Ve[0],0,&Verre[0]);

 gr2->SetMarkerStyle(21);
  gr2->SetMarkerColor(kRed);
gr2->SetLineColor(kRed);

gr2->Draw("PL SAME");

ifstream infile3("transp.txt");

double v3,t,errt;
vector<double> Vv3,Vt,Verrt;

while(infile3>>v3>>t>>errt){
Vv3.push_back(v3);
Vt.push_back(t);
Verrt.push_back(errt);
}

int n3 = Vv3.size();
for (int i=0;i<n3;i++)
{std::cout<<Vt[i];
}
TGraphErrors* gr3 = new TGraphErrors(n3,&Vv3[0],&Vt[0],0,&Verrt[0]);

 gr3->SetMarkerStyle(22);
  gr3->SetMarkerColor(kBlack);
gr3->SetLineColor(kBlack);

gr3->Draw("PL SAME");
gPad->Update();

auto leg = new TLegend(0.65,0.75,0.89,0.89);
leg->AddEntry(gr,"Collection Efficiency","pe");
leg->AddEntry(gr2,"Extraction Efficiency","pe");
leg->AddEntry(gr3,"Transparency","pe");
//leg->SetBorderSize(0);
leg->SetFillStyle(0);
leg->Draw();

auto leg2 = new TLegend(0.65,0.75,0.89,0.89);
leg2->SetFillStyle(0);
leg2->AddEntry((TObject*)0,"Gas: Ar/CO_{2} (70/30 %) ","");
leg2->AddEntry((TObject*)0,"Pressure : 1 atm","");
leg2->Draw();
}
