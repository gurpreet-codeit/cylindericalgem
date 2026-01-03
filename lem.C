#include <TApplication.h>
#include <TCanvas.h>
#include <TH1F.h>

#include <iostream>
#include <fstream>
#include <math.h>

#include "Garfield/AvalancheMicroscopic.hh"
#include "Garfield/ComponentElmer.hh"
#include "Garfield/MediumMagboltz.hh"
#include "Garfield/Random.hh"
#include "Garfield/Sensor.hh"
#include "Garfield/ViewDrift.hh"
#include "Garfield/ViewFEMesh.hh"
#include "Garfield/ViewField.hh"

#define PI 3.14159
using namespace Garfield;

int main(int argc, char* argv[]) {
  TApplication app("app", &argc, argv);
  
  // Setup the gas.                                                             
  MediumMagboltz gas("ar", 70., "co2", 30.);
  gas.SetTemperature(293.15);
  gas.SetPressure(760.);
  gas.Initialise(true);
  // Set the Penning transfer efficiency.                                       
  constexpr double rPenning = 0.57;
  constexpr double lambdaPenning = 0.;
  gas.EnablePenningTransfer(rPenning, lambdaPenning, "ar");
  // Load the ion mobilities.
  gas.LoadIonMobility("IonMobility_Ar+_Ar.txt");

  // Load the field map.                                                        
  ComponentElmer fm;
  fm.Initialise("mesh.header", "mesh.elements", "mesh.nodes",
      "dielectrics.dat", "gemcell.result", "cm");
  fm.EnablePeriodicityX();
  fm.EnableMirrorPeriodicityY();
  fm.PrintRange();

  // Associate the gas with the corresponding field map material.               
  fm.SetGas(&gas);
  fm.PrintMaterials();
  // fm.Check();                                                                

  // Dimensions of the LEM [cm]                                                 
  const float lem_th = 0.047;
// copper thickness
const float lem_cpth = 0.0035;
// LEM pitch in cm
const float lem_pitch = 0.08;
// X-width of drift simulation will cover between +/- axis_x
const float axis_x = 0.1;
// Y-width of drift simulation will cover between +/- axis_y
const float axis_y = 0.1;  
const float axis_z = 0.45 + lem_th + lem_cpth;

//creating a sensor
Sensor sensor;
sensor.AddComponent(&fm);
sensor.SetArea(-axis_x, -axis_y, -axis_z, axis_x, axis_y, axis_z);

//avalanche
AvalancheMicroscopic aval;

//Custom code
//TH1F hEnergy("hEnergy", "Electron energy", 100, 0., 1.);

// Pass the histogram to the avalanche class
//aval.EnableElectronEnergyHistogramming(&hEnergy);
// Ended

aval.SetSensor(&sensor);
aval.SetCollisionSteps(100);

//Drift Lines Visualization
ViewDrift viewdrift;
viewdrift.SetArea(-axis_x, -axis_y, -axis_z, axis_x, axis_y, axis_z);
aval.EnablePlotting(&viewdrift);

//Initial launch
float avg;
int nevents = 1;
// writing to a file
std::ofstream myFile;
myFile.open("spread_data_arco2_30_100_1500_1000.txt",std::ios::app);
std::ofstream myFile2;
myFile2.open("ne_ni_arco2_30_100_1000_1500.txt",std::ios::app);
for (int i=1;i<=nevents;i++)
{
std::cout<<"Event : "<<i<<"\n";
float zi = 0.2;
float ri = (lem_pitch)*RndmUniform();
float thetai = RndmUniform()*2*PI;
//float xi = ri*cos(thetai);
//float yi = ri*sin(thetai);
float energy = 0.1;
aval.AvalancheElectron(0.,0.,zi,0.,0.,0.,0.,0.);
//Custom Code
//if(i<=3)
//{
for (const auto& electron : aval.GetElectrons()) {
    const auto& endPoint = electron.path.back();
    //std::cout << "End point: " << endPoint.x << ", " 
            //  << endPoint.y << ", " << endPoint.z << std::endl;
myFile <<endPoint.x<<"\t"<<endPoint.y<<"\t"<<endPoint.z<<std::endl;
}

//Ended
int ne = 0,ni = 0;
aval.GetAvalancheSize(ne,ni);
std::cout<<"\n...Avalanche completed with "<<aval.GetNumberOfElectronEndpoints()<<" electron tracks.\nand gain = "<<ne<<"\nand ni = "<<ni<<"\n";
myFile2 <<ne<<"\t"<<ni<<std::endl;
avg+=ne;
}
myFile.close();
myFile2.close();
avg/=(float)nevents;
std::cout<<"\nAverage Gain = "<<avg<<"\n";

  //ViewField viewfield(&fm);
  ViewFEMesh viewfemesh(&fm);

 TCanvas* cf = new TCanvas("cf", "", 600, 600);
 
 
    // Set the normal vector of the viewing plane (xz plane).                   
    //viewfield.SetPlane(0, -1, 0, 0, 0, 0);
    // Set the plot limits in the current viewing plane.                        
    //viewfield.SetArea(-axis_x, -axis_z, axis_x, axis_z);
   //viewfield.SetNumberOfContours(40);
   //viewfield.SetNumberOfSamples2d(30, 30);
   
    //viewfield.SetCanvas(cf);
    //viewfield.PlotContour();

 //TCanvas* cs = new TCanvas("cs", "", 600, 600);
 
 viewfemesh.SetArea(-axis_x,-axis_y,-axis_z,axis_x,axis_y,axis_z);
 viewfemesh.SetCanvas(cf);
 viewfemesh.SetComponent(&fm);
 viewfemesh.SetPlane(0, -1, 0, 0, 0, 0);
 viewfemesh.SetFillMesh(1);
 viewfemesh.SetColor(1,kGray);
 viewfemesh.SetColor(2,kYellow + 3);
 viewfemesh.SetColor(3,kYellow + 3);
 viewfemesh.EnableAxes();
 viewfemesh.SetXaxisTitle("x (cm)");
 viewfemesh.SetYaxisTitle("z (cm)");
 viewfemesh.SetViewDrift(&viewdrift);
 viewfemesh.Plot();

app.Run();

}
