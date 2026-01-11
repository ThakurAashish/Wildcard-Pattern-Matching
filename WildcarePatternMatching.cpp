#include <bits/stdc++.h>
using namespace std;

// bool strmatch(char str[], char pattern [] , int n , int m ){
//     // empty pattern can only match with empty string
//     if(m ==0)
//         return (n == 0);

//     // lookup table for stroing results of subproblem
//     bool lookup[n+1][m+1];

//     // initialize lookup table to false
//     memset(lookup,false, sizeof(lookup));

//     // empty pattern can match with empty string
//     lookup[0][0] =true;

//     // only '*' can match with empty string
//     for(int j = 1 ; j <= m ; j++)
//         if(pattern [j-1] == '*')
//             lookup[0][j] = lookup[0][j-1];

//     // fill the table in bottm-up
//     for(int i = 1 ; i<=n; i++){
//         for(int j = 1 ; j <= m ; j++){
//             if(pattern[j-1] == '*')
//                 lookup[i][j] = lookup[i][j-1]||lookup[i-1][j];

//     else if(pattern [j-1] == '?' || str[i-1] == pattern[j-1])
//         lookup[i][j] = lookup[i-1][j-1];

//         // if charaters dont match
//         else
//             lookup[i][j]= false;
//         }
//     }
//     return lookup[n][m];
// }
// int main()
// {
//     char str[] ="baaabab";
//     char pattern[] ="****ba*****ab";

//     if((strmatch(str, pattern , strlen(str), strlen(pattern))))
//         cout<<"Yes" <<endl;
//     else
//         cout<<"No" <<endl;
//     return 0;
// }

// DP memoization Solution

vector<vector<int>> dp;
int finding(string &s, string &p, int n, int m)
{
    // return 1 if n and m are negative
    if (m < 0 && m < 0)
        return 1;

    // return 0 if m  is negative
    if (m < 0)
        return 0;

    // return n if n is negative
    if (n < 0)
    {
        // while m is positive
        while (m >= 0)
        {
            if (p[m] != '*')
                return 0;
            m--;
        }
        return 1;
    }
    // if DP state is not visited
    if (dp[n][m] == -1)
    {
        if (p[m] == '*')
        {
            return dp[n][m] = finding(s, p, n - 1, m) || finding(s, p, n, m - 1);
        }
        else
        {
            if (p[m] != s[n] && p[m] != '?')
                return dp[n][m] = 0;
            else
                return dp[n][m] = finding(s, p, n - 1, m - 1);
        }
    }
    // return dp[n][m] if dp state is previsited
    return dp[n][m];
}
bool isMatch(string s, string p)
{
    dp.clear();

    // resize the dp array
    dp.resize(s.size() + 1, vector<int>(p.size() + 1, -1));
    return dp[s.size()][p.size()] = finding(s, p, s.size() - 1, p.size() - 1);
}
int main()
{
    string str = "baaabab";
    string pattern = "****ba*****ab";

    if (isMatch(str, pattern))
        cout << "Yes" << endl;
    else
        cout << "No" << endl;
    return 0;
}
