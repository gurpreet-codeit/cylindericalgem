void hist() {
 TH1D* h1 = new TH1D("h1","X Spread at Anode;X cordinate(um) ----->;No of electrons",1000,-1000,1000);
 TH1D* h2 = new TH1D("h2","Y Spread at Anode;Y cordinate(um) ----->;No of electrons",1000,-1000,1000);
 ifstream infile("data_arco2_30_100_1500_1000.txt");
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
 c1->SaveAs("xSpreadarco2_30_1500.png");
 TCanvas *c2 = new TCanvas("c2","Y Spread",800,500);
 c2->SaveAs("ySpreadarco2_30_1500.png");
 h2->Draw("hist");
 
 }
