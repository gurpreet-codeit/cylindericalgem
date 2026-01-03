void hist1() {
 TH1D* h1 = new TH1D("h1","X Spread at Anode for Ar/CO_{2} 70/30 %;X cordinate(um) ----->;No of electrons",1000,-1000,1000);
 TH1D* h2 = new TH1D("h2","Y Spread at Anode for Ar/CO_{2} 70/30 %;Y cordinate(um) ----->;No of electrons",1000,-1000,1000);
 ifstream infile("spread_data_arco2_30_100_1500_1000.txt");
 ofstream infile2("test.txt");
 double x,y,z,r1,r;
 while(infile>>x>>y>>z)
 {
 if(z == (-0.227))
 {
 //r1 = (x*x+y*y);
 if(y == 0.)
 {
 h1->Fill(x*10000);
 //std::cout<<"x = "<<x<<" and y = "<<y<<std::endl;
 //h2->Fill(y*10000);
 }
 }}
 infile.close();
 infile2.close();
 TCanvas *c1 = new TCanvas("c1","X Spread",800,500);
 h1->Draw("hist");
 /*
 TF1 *gausX = new TF1("gausX", "gaus", -400, 400);
gausX->SetLineColor(kRed);
gausX->SetLineWidth(2);

h1->Fit(gausX, "R+");

TPaveText *pt = new TPaveText(0.58, 0.72, 0.88, 0.88, "NDC");
pt->SetFillStyle(0);   // transparent
pt->SetBorderSize(1);  

pt->AddText("Gaussian Fit");
pt->AddText("#mu = -1.12 +/- 1.18");
pt->AddText("#sigma = 220.79 +/- 1.19");
pt->AddText(Form("#chi^{2}/ndf = 417.747/403"));
pt->Draw();
*/
// c1->SaveAs("xSpreadarco2_30_1500.png");
 
// TCanvas *c2 = new TCanvas("c2","Y Spread",800,500);
// h2->Draw("hist");
 //c2->SaveAs("ySpreadarco2_30_1500.png");
 }
