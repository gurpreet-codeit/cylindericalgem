void anal()
{
ifstream infile("data_arco2_30_100_1100_1000.txt");
const float lem_th = 0.047;
const float lem_cpth = 0.0035;
float a = lem_th/2+lem_cpth;

float coll = 0.,ex = 0.;
int count1 = 0,count2 = 0,count3 = 0,anode = 0;

double x,y,z;
while(infile>>x>>y>>z)
{
if(z >=a){
count1+=1;
}
if (z < a && z >= -a)
{
count2+=1;
}
if(z < -a && z > - 0.227 )
{
count3+=1;
} 
if(z == -0.227)
{
anode+=1;
}

}
coll = (1000-count1)/(float)(1000);
ex = (count3+anode)/(float)(count2+count3+anode);
std::cout<<"Collection Efficeincy ="<<coll<<std::endl;
std::cout<<"Extraction Efficiency ="<<ex<<std::endl;
}
