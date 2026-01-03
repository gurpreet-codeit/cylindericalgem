void gainplot()
{
gPad->SetLogy();
gPad->SetGrid();
ifstream infile("gaindata.txt");

double x,y1,y2;
vector<double> vx, vy1, vy2;

while(infile>>x>>y1>>y2){
vx.push_back(x);
vy1.push_back(y1);
vy2.push_back(y2);
}

int n = vx.size();


TGraph *g1 = new TGraph(n,&vx[0],&vy1[0]);

TGraph *g2 = new TGraph(n,&vx[0],&vy2[0]);

g1->SetMarkerStyle(20);
g1->SetMarkerColor(kBlue);
g1->SetLineColor(kBlue);

g2->SetMarkerStyle(21);
g2->SetMarkerColor(kRed);
g2->SetLineColor(kRed);

g1->SetTitle(";Voltage(THGEM)(V) ----->;Gain ----->");
g1->GetYaxis()->SetRangeUser(0.1,1e5);
g1->Draw("APL");

g2->Draw("PL SAME");

auto leg = new TLegend(0.65,0.75,0.89,0.89);
leg->AddEntry(g1,"Real Gain","lp");
leg->AddEntry(g2,"Effective Gain","lp");
leg->SetBorderSize(0);
leg->SetFillStyle(0);
leg->Draw();

auto leg2 = new TLegend(0.65,0.75,0.89,0.89);
leg2->SetBorderSize(0);
leg2->SetFillStyle(0);
leg2->AddEntry((TObject*)0,"Gas: Ar/Co2 (70/30)","");
leg2->AddEntry((TObject*)0,"Pressure : 1 atm","");
leg2->Draw();
}
