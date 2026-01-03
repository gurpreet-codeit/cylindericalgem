void anal5()
{
ifstream infile("collectioneff.txt");
ifstream infile2("extractioneff.txt");
ifstream infile3("extractioneff.txt");
ifstream infile4("collectioneff.txt");

int x;
int count = 999;
float ceff = 0.0;
while(infile>>x)
{
ceff+=x;
}
ceff/=count;

float y;
float exeff = 0.0;
while(infile2>>y)
{
exeff+=y;
//
}
exeff/=count;
std::cout<<exeff<<std::endl;

double var1 = 0.0,var2 = 0.0;
float dev1 = 0.0,dev2 = 0.0;
while(infile4>>x)
{
dev1 = (x-ceff);
var1+=(dev1*dev1);
}
var1/=count;
std::cout<<"Collection efficiency is "<<ceff<<std::endl;
std::cout<<"Variance is "<<var1<<std::endl;

float z;
while(infile3>>z)
{
dev2 = (z-exeff);
var2+=(dev2*dev2);
//std::cout<<var2<<std::endl;
}
var2/=count;
std::cout<<"Extraction efficiency is "<<exeff<<std::endl;
std::cout<<"Variance is "<<var2<<std::endl;


}
