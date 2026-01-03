void hist() {
 TH1D* h1 = new TH1D("h1","X Spread at Anode for Ar/CO_{2} 80/20 % ;X cordinate(um) ----->;No of electrons -------->",1000,-1000,1000);
 TH1D* h2 = new TH1D("h2","Y Spread at Anode for Ar/CO_{2} 80/20 %;Y cordinate(um) ----->;No of electrons ------->",1000,-1000,1000);

h1->SetMaximum(1600);
h2->SetMaximum(1600);
 ifstream infile("spread_data_arco2_20_100_1500_1000.txt");
 double x,y,z;
 while(infile>>x>>y>>z)
 {
 if(z == (-0.227))
 {
 h1->Fill(x*10000);
 //std::cout<<"x = "<<x<<" and y = "<<y<<std::endl;
 h2->Fill(y*10000);
 }
 }
 infile.close();
 

 TCanvas *c1 = new TCanvas("c1","X Spread",800,500);
h1->Draw("hist");
//h1->Fit("gaus", "R", "", -300, 300);

 c1->Update();
// c1->SaveAs("xSpreadarco2_20_1500.png");
 
 //TCanvas *c2 = new TCanvas("c2","Y Spread",800,500);
// h2->Draw("hist");

TF1 *gausX = new TF1("gausX", "gaus", -300, 300);
gausX->SetLineColor(kRed);
gausX->SetLineWidth(2);

h1->Fit(gausX, "R+");

TPaveText *pt = new TPaveText(0.58, 0.72, 0.88, 0.88, "NDC");
pt->SetFillStyle(0);   // transparent
pt->SetBorderSize(1);  

pt->AddText("Gaussian Fit");
pt->AddText("#mu = 1.43 +/- 0.74");
pt->AddText("#sigma = 258.84 +/- 1.21");
pt->AddText(Form("#chi^{2}/ndf = 297.75/297"));
pt->Draw();

 //c2->SaveAs("ySpreadarco2_20_1500.png");
 }
