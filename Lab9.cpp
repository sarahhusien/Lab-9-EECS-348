
#include <iostream> 
#include <fstream> 
#include <vector> 
#include <iomanip> 
#include <string> 

using namespace std; // can write cout instead of std::cout
using Matrix = vector<vector<int>>; // 2D vector

void printMatrix(const Matrix& M) { // prints matrix
    int n = (int)M.size(); // number of rows
    for (int r = 0; r < n; r++) { // go through rows
        for (int c = 0; c < n; c++) { // go through columns
            cout << setw(6) << M[r][c]; // print value with space
        }
        cout << "\n"; // new line after each row
    }
}

Matrix addMatrices(const Matrix& A, const Matrix& B) { // adds two matrices
    int n = (int)A.size(); // get size
    Matrix C(n, vector<int>(n, 0)); // create result matrix
    for (int r = 0; r < n; r++) { // rows
        for (int c = 0; c < n; c++) { // columns
            C[r][c] = A[r][c] + B[r][c]; // add values
        }
    }
    return C; // return new matrix
}

Matrix multiplyMatrices(const Matrix& A, const Matrix& B) { // multiplies matrices
    int n = (int)A.size(); // get size
    Matrix C(n, vector<int>(n, 0)); // result matrix
    for (int r = 0; r < n; r++) { // row of A
        for (int c = 0; c < n; c++) { // column of B
            int sum = 0; // temp sum
            for (int k = 0; k < n; k++) { // move along row and col
                sum += A[r][k] * B[k][c]; // multiply and add
            }
            C[r][c] = sum; // store final sum
        }
    }
    return C; // return new matrix
}

pair<long long,long long> diagonalSums(const Matrix& M) { // sums both diagonals
    int n = (int)M.size(); // get size
    long long mainSum = 0; // main diagonal
    long long secSum = 0; // second diagonal
    for (int i = 0; i < n; i++) { // go through diagonals
        mainSum += M[i][i]; // main diagonal sum
        secSum += M[i][n - 1 - i]; // second diagonal sum
    }
    return {mainSum, secSum}; // return both
}

bool swapRows(Matrix& M, int r1, int r2) { // swaps rows
    int n = (int)M.size(); // get size
    if (r1 < 0 || r2 < 0 || r1 >= n || r2 >= n) return false; // invalid
    swap(M[r1], M[r2]); // swap full rows
    return true; // success
}

bool swapCols(Matrix& M, int c1, int c2) { // swaps columns
    int n = (int)M.size(); // get size
    if (c1 < 0 || c2 < 0 || c1 >= n || c2 >= n) return false; // invalid
    for (int r = 0; r < n; r++) swap(M[r][c1], M[r][c2]); // swap per row
    return true; 
}

bool updateCell(Matrix& M, int r, int c, int newVal) { // updates one cell
    int n = (int)M.size(); // get size
    if (r < 0 || c < 0 || r >= n || c >= n) return false; // invalid
    M[r][c] = newVal; // update cell
    return true; 
}

bool loadFromFile(const string& filename, int& N, Matrix& A, Matrix& B) { // reads file
    ifstream fin(filename); // open file
    if (!fin) return false; // if fail
    fin >> N; // read size
    if (!fin || N <= 0) return false; // invalid size
    A.assign(N, vector<int>(N, 0)); // set size for A
    B.assign(N, vector<int>(N, 0)); // set size for B
    for (int r = 0; r < N; r++) for (int c = 0; c < N; c++) fin >> A[r][c]; // read A
    for (int r = 0; r < N; r++) for (int c = 0; c < N; c++) fin >> B[r][c]; // read B
    return true; 
}

void showMenu() { // prints menu
    cout << "\n=== Matrix Menu ===\n";
    cout << "1) Add A + B\n";
    cout << "2) Multiply A * B\n";
    cout << "3) Diagonal sums of A\n";
    cout << "4) Swap two rows in A\n";
    cout << "5) Swap two columns in A\n";
    cout << "6) Update one cell in A\n";
    cout << "0) Quit\n";
    cout << "Choose: ";
}

int main() { // main program
    string filename; // file name
    cout << "Enter input file name: "; // ask for file
    cin >> filename; // get file name
    int N = 0; // matrix size
    Matrix A, B; // matrices
    if (!loadFromFile(filename, N, A, B)) { // try loading
        cout << "Error: could not read file.\n"; // fail message
        return 1; // stop
    }
    cout << "\nMatrix size N = " << N << "\n\n"; // print size
    cout << "Matrix A:\n"; // label A
    printMatrix(A); // print A
    cout << "\nMatrix B:\n"; // label B
    printMatrix(B); // print B
    while (true) { // repeat until quit
        showMenu(); // show options
        int choice; // user choice
        cin >> choice; // get input
        if (choice == 0) { cout << "Goodbye.\n"; break; } // quit
        else if (choice == 1) { Matrix C = addMatrices(A, B); cout << "\nA + B:\n"; printMatrix(C); } // add
        else if (choice == 2) { Matrix C = multiplyMatrices(A, B); cout << "\nA * B:\n"; printMatrix(C); } // multiply
        else if (choice == 3) { auto sums = diagonalSums(A); cout << "\nMain diagonal sum: " << sums.first << "\nSecond diagonal sum: " << sums.second << "\n"; } // diagonals
        else if (choice == 4) { int r1, r2; cout << "Enter two row indices: "; cin >> r1 >> r2; if (swapRows(A, r1, r2)) { cout << "\nAfter row swap:\n"; printMatrix(A); } else cout << "Invalid.\n"; } // swap rows
        else if (choice == 5) { int c1, c2; cout << "Enter two column indices: "; cin >> c1 >> c2; if (swapCols(A, c1, c2)) { cout << "\nAfter column swap:\n"; printMatrix(A); } else cout << "Invalid.\n"; } // swap cols
        else if (choice == 6) { int r, c, v; cout << "Enter row col value: "; cin >> r >> c >> v; if (updateCell(A, r, c, v)) { cout << "\nAfter update:\n"; printMatrix(A); } else cout << "Invalid.\n"; } // update
        else cout << "Invalid choice.\n"; // wrong number
    }
    return 0; 
}
