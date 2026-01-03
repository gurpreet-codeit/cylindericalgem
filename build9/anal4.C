void anal4()
{
ifstream infile1("ne_ni_arco2_30_100_1800_1000.txt");

int m,n;
int nn[451];
int sum = 0;
int i = 0;
while(infile1>>m>>n)
{
nn[i] = n;
sum+=n;
if(sum==204717)
break;
i+=1;
}
std::cout<<sum<<std::endl;
std::cout<<i<<std::endl;
ifstream infile2("spread_data_arco2_30_100_1800_1000.txt");
const float lem_th = 0.047;
const float lem_cpth = 0.0035;
float a = lem_th/2+lem_cpth;

float coll = 0.,ex = 0.;
int count1 = 0,count2 = 0,count3 = 0,anode = 0;

int k = 0;
double x,y,z;

ofstream outfile1("extractioneff.txt");
ofstream outfile2("collectioneff.txt");

float avgex = 0.,avgcoll = 0.;
while(infile2>>x>>y>>z)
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
nn[k]-=1;
if(nn[k]<=0)
{
if((count2+count3+anode)!=0)
{
if (count1==0)
{coll = 1;}
if (count1!=0)
{coll = 0;}
ex = (count3+anode)/(float)(count2+count3+anode);
//std::cout<<"Collection Efficiency ="<<ex<<std::endl;
outfile1<<ex<<std::endl;
outfile2<<coll<<std::endl;
avgex+=ex;
avgcoll+=coll;
count1 = 0;
count2 = 0;
count3 = 0;
anode = 0;
}

k+=1;
}
}
avgcoll/=76;
avgex/=76;
std::cout<<"Average Extraction Efficiency ="<<avgex<<std::endl;
std::cout<<"Average Collection Efficiency ="<<avgcoll<<std::endl;

}
