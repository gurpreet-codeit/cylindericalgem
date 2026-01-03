void anal5()
{
ifstream infile("collectioneff.txt");
//ifstream infile2("ne_ni_arco2_30_100_1500_1000.txt");

int x;
float ceff = 0.0;
while(infile>>x)
{
ceff+=x;
}
ceff/=1000;

float sd = 0.0;
float dev = 0.0;
while(infile>>x)
{
dev = (x-ceff);
sd+=(dev*dev);
}
sd/=1000;
std::cout<<"Collection efficiency is "<<ceff<<std::endl;
std::cout<<"Variance is "<<sd<<std::endl;

}
