#include <iostream>
#include <fstream>

using namespace std;

const int SIZE = 4;     // Global variable for matrix size

// Matrix class definition given from template
class Matrix
{
private:
    int data[SIZE][SIZE];   // 2D array for matrix data (using int for simplicity)

public:
    void readFromStdin(ifstream &file);             // 1. Read values from stdin into a matrix
    void display() const;                           // 2. Display a matrix
    Matrix operator+(const Matrix& other) const;    // 3. Add two matrices (operator overloading for +)
    Matrix operator*(const Matrix& other) const;    // 4. Multiply two matrices (operator overloading for *)
    int sumOfDiagonals() const;                     // 5. Compute the sum of matrix diagonal elements
    void swapRows(int row1, int row2);              // 6. Swap matrix rows
};

// readFromStdin loops through the rows and columns of the matrix to read each number from the
// matrix in the text file.
void Matrix::readFromStdin( ifstream &file )
{
    for ( int i = 0; i < SIZE; i++ )
    {
        for ( int j = 0; j < SIZE; j++ )
        {
            file >> data[i][j];
        }
    }
}

// display loops through the rows and columns of the matrix to print out each value with a space
// in between for readability, then endsline to go onto the next line after the row is finished.
void Matrix::display() const
{
    for ( int i = 0; i < SIZE; i++ )
    {
        for ( int j = 0; j < SIZE; j++ )
        {
            cout << data[i][j] << " ";
        }
        cout << endl;
    }
}

// operator+ calls Matrix to store the result. Afterwards, it loops through the rows and columns of
// the matrix to add the values of the two matrices and put them in the new result matrix and return.
Matrix Matrix::operator+( const Matrix& other ) const
{
    Matrix result;

    for ( int i = 0; i < SIZE; i++ )
    {
        for ( int j = 0; j < SIZE; j++ )
        {
            result.data[i][j] = data[i][j] + other.data[i][j];
        }
    }

    return result;
}

// operator* calls Matrix to store the result. Afterwards, it loops through the rows of the first 
// matrix and columns of the second matrix then initializes the matrix to 0 as a starting point. 
// We loop a third time to multiply the row and rolumns to store and later return our new result
// matrix.
Matrix Matrix::operator*(const Matrix& other) const
{
    Matrix result;

    for ( int i = 0; i < SIZE; i++ )
    {
        for ( int j = 0; j < SIZE; j++ )
        {
            result.data[i][j] = 0;

            for ( int k = 0; k < SIZE; k++ )
            {
                result.data[i][j] += data[i][k] * other.data[k][j];
            }
        }
    }

    return result;
}

// sumofDiagonals loops through the matrix and first sums the diagonal values, then the second
// diagonal values to return the total sum of the diagonals
int Matrix::sumOfDiagonals() const
{
    int sum = 0;

    for ( int i = 0; i < SIZE; i++ )
    {
        sum += data[i][i];
        sum += data[i][SIZE - 1 - i];
    }

    return sum;
}

// swapRows checks if the row is invalid, and if it is it outputs an error message. If valid, the
// loop swaps each element in the row by firstly storing row1 into temp, then replacing row1 as row2
// to put that stored row1 into row2 using temp.
void Matrix::swapRows(int row1, int row2)
{
    if ( row1 >= 0 && row1 < SIZE && row2 >= 0 && row2 < SIZE )
    {
        for ( int i = 0; i < SIZE; i++ )
        {
            int temp = data[row1][i];
            data[row1][i] = data[row2][i];
            data[row2][i] = temp;
        }
    }
    else
    {
        cout << "Error! Invalid row numbers!" << endl;
    }
}

int main()
{
    // Opening the text file named "matrix-data.txt". If the file cannot be opened, we output an
    // error message.
    ifstream file( "matrix-data.txt" );

    if ( !file )
    {
        cout << "Error! File could not be opened!" << endl;
        return 1;
    }
    
    // Creating our matrix objects
    Matrix m1, m2, m3, m4;

    // Reading two matrices from the text file and displaying them
    m1.readFromStdin( file );
    m2.readFromStdin( file );

    cout << "Matrix 1:" << endl;
    m1.display();

    cout << endl;
    cout << "Matrix 2:" << endl;
    m2.display();

    // Adding the two matrices and displaying them
    m3 = m1 + m2;
    cout << endl;
    cout << "Addition:" << endl;
    m3.display();

    // Multiplying the first two matrices and displaying them
    m4 = m1 * m2;
    cout << endl;
    cout << "Multiplication:" << endl;
    m4.display();

    // Summing the diagonals of the first matrix and displaying the result
    cout << endl;
    cout << "Sum of diagonals of Matrix 1: " << m1.sumOfDiagonals() << endl;

    // Swapping rows from the second matrix and displaying the result
    cout << endl;
    cout << "Matrix 2 after swapping row 1 and row 3:" << endl;
    m2.swapRows(1, 3);
    m2.display();

    file.close();   // Closing the file

    return 0;
}
