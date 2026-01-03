void anal2()
{
ifstream infile("ne_ni_arco2_30_100_1900_1000.txt");

int x,y;
float gain = 0.0;
while(infile>>x>>y)
{
gain+=x;
}
gain/=148;
std::cout<<"Real Gain is "<<gain<<std::endl;
}
