void gplot()
{
ifstream infile("gaindata2.txt");

double v,g,err;
vector<double> vv,gg,gerr;

while(infile>>v>>g>>err){
vv.push_back(v);
gg.push_back(g);
gerr.push_back(err);
}

int n = vv.size();

TGraphErrors* gr = new TGraphErrors(n,&vv[0],&gg[0],0,&gerr[0]);

 gr->SetMarkerStyle(20);
  gr->SetMarkerSize(1.2);
  gr->SetLineWidth(2);
  gr->SetTitle("GEM Gain vs Voltage;GEM Voltage (V);Real Gain");
  
   TCanvas* c = new TCanvas("c", "Gain vs Voltage", 800, 600);
  c->SetGrid();
  gr->Draw("AP"); 
  
  gPad->SetLogy();                                   

  gr->GetYaxis()->SetRangeUser(0.1, 1e5);
gPad->Update();
}
