using namespace std;
class Solution{
  public:
  vector<double>internalAngles(vector<int>&s){
    sort(s.begin(),s.end());
    double a=s[0],b=s[1],c=s[2];
    if(a+b<=c)return{};
      double pi=3.141592653589793, A=acos((b*b+c*c-a*a)/(2*b*c))*180/pi, B=acos((a*a+c*c-b*b)/(2*a*c))*180/pi;
    double C=180-A-B;
    vector<double>v={A,B,C};
    sort(v.begin(),v.end());
    return v;
  }
};
