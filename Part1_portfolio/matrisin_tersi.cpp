#include <iostream>
#include <vector>

using namespace std;

void solve(){
    vector<vector<int>> matrix = {{4, 7}, {2, 6}}; 
    
    
    double det = matrix[0][0] * matrix[1][1] - matrix[0][1] * matrix[1][0];
    
    if(det != 0){
      
        vector<vector<double>> A_inv = {
            { matrix[1][1] / det, -matrix[0][1] / det},
            {-matrix[1][0] / det,  matrix[0][0] / det}
        };
        
        for (const auto& row : A_inv){
            for (double value : row){
                cout << value << " ";
            }
            cout << endl;
        }
    }
}

int main(){
    solve();
    return 0;
}