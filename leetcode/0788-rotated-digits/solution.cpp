class Solution {
public:
    int rotatedDigits(int n) {
        int ans=0;
        for(int i=1;i<=n;i++)
        {
            int a=i;
            bool c=true,f=false;
            while(a)
            {
                int r=a%10;
                if(r==3||r==4||r==7){c=false;break;}
                if(r==2||r==5||r==6||r==9)f=true;
                a/=10;
            }
            if(c&&f)ans++;
        }
        return ans;
    }
};
