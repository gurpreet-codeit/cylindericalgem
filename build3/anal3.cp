void anal3()
{
ifstream infile("ne_ni_arco2_30_100_1400_1000.txt");
ifstream infile2("ne_ni_arco2_30_100_1400_1000.txt");

int x,y;
float gain = 0.0;
while(infile>>x>>y)
{
gain+=x;
}
gain/=1000;

float sd = 0.0;
float dev = 0.0;
while(infile2>>x>>y)
{
dev = (x-gain);
sd+=(dev*dev);
}
sd/=1000;
std::cout<<"Real Gain is "<<gain<<std::endl;
std::cout<<"Variance is "<<sd<<std::endl;

}
