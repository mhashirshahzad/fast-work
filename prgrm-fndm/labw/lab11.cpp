#include<iostream>

using namespace std;


void takeInputMatrix(int matrix[10][10], int& rowSize, int& colSize);
void takeInputMatrix0or1(int matrix[10][10], int& rowSize, int& colSize);
void takeInputMatrix(char matrix[10][10], int& rowSize, int& colSize);

void outputMatrix(int matrix[10][10], int rowSize, int colSize);

void problem1();
void problem2();
void problem3();
void problem4();

void problem5();
void problem6();
void findWord(char matrix[10][10], char word[10], int rowSize, int colSize);

void problem7();
void problem8();


int main() {
	cout << "\n\nProblem 1\n\n";
	problem6();
}

void problem8() {
	cout << "\n========== Problem 8 ==========\n";
	const int MAX = 10;
	int maze[MAX][MAX], vis[MAX][MAX] = { 0 };
	int N, M;

	takeInputMatrix0or1(maze, N, M);

	int dr[5] = { 0,-1,1,0,0 };
	int dc[5] = { 0,0,0,-1,1 };
	int sr[MAX * MAX], sc[MAX * MAX], sdir[MAX * MAX];
	int top = -1;
	bool found = false;
	if (maze[0][0] == 1) {
		top = 0;
		sr[0] = 0;
		sc[0] = 0;
		sdir[0] = 1;
		vis[0][0] = 1;

		while (top >= 0) {
			int r = sr[top];
			int c = sc[top];

			if (r == N - 1 && c == M - 1) {
				if (!found) {
					cout << "All Possible paths: " << endl;
					found = true;
				}

				for (int i = 0;i < top;i++) {
					int path = sdir[i] - 1;
					if (path == 1)
						cout << "Up";
					else if (path == 2)
						cout << "Down";
					else if (path == 3)
						cout << "Left";
					else if (path == 4)
						cout << "Right";

					if (i < top - 1)
						cout << " -> ";
				}
				cout << endl;

				vis[r][c] = 0;
				top--;
				continue;
			}
			if (sdir[top] > 4) {
				vis[r][c] = 0;
				top--;
				continue;
			}
			int d = sdir[top];
			sdir[top]++;

			int nr = r + dr[d];
			int nc = c + dc[d];
			if (nr >= 0 && nr < N && nc >= 0 && nc < M && maze[nr][nc] == 1 && vis[nr][nc] == 0) {
				vis[nr][nc] = 1;
				top++;

				sr[top] = nr;
				sc[top] = nc;
				sdir[top] = 1;

			}
		}
	}
	if (!found) {
		cout << "No path found" << endl;
	}
}
void problem7() {
	int grid[10][10];
	int N, M;
	takeInputMatrix0or1(grid, N,M);


	int stackR[10000], stackC[10000];
	int dr[4] = { 0,0,1,-1 };
	int dc[4] = { 1,-1,0,0 };

	int groups = 0;
	for (int i = 0;i < N;i++) {
		for (int j = 0;j < M;j++) {
			if (grid[i][j] == 1) {
				groups++;
				grid[i][j] = 0;

				int top = 0;
				stackR[top] = i;
				stackC[top] = j;
				top++;

				while (top > 0) {
					top--;
					int cr = stackR[top];
					int cc = stackC[top];

					for (int d = 0;d < 4;d++) {
						int nr = cr + dr[d];
						int nc = cc + dc[d];

						if (nr >= 0 && nr < N && nc >= 0 && nc < M && grid[nr][nc] == 1) {
							grid[nr][nc] = 0;
							stackR[top] = nr;
							stackC[top] = nc;
							top++;
						}
					}
				}
			}
		}
	}

	cout << "Total connected groups: " << groups << endl;

}
void problem5() {
	cout << "Use this as input (def case) \n";
	cout << "4 4 C A T S D O G R B I R D F I S H\n\n";
	char matrix[10][10];
	int rows, cols;
	takeInputMatrix(matrix, rows, cols);

	char c[10] = "dog";
	cout << "Enter a word (at max 10 characters)";
	cin >> c;
	cout << "Finding word" << c;
	findWord(matrix, c, rows, cols);

}

void problem6() {
	cout << "Use this as input (def case) \n";
	cout << "4 4 C A T S D O G R B I R D F I S H\n\n";
	char matrix[10][10];
	int rows, cols;
	takeInputMatrix(matrix, rows, cols);

	unsigned int k = 0;
	while ( k < 1 || k > 5 ) {
		cout << "Enter k  (1 till 5)";
		cin >> k;
	}
	for (int i  = 0; i < k; i++) {
		char c[10] = "dog";
		cout << "Enter a word (at max 10 characters)";
		cin >> c;
		cout << "Finding word" << c;
		findWord(matrix, c, rows, cols);
	}

}

void findWord(char matrix[10][10], char word[10], int rowSize, int colSize) {
	int wordSize = 0;
	while(word[wordSize] != '\n') wordSize++;

	bool found = false;
	int ansRow = -1, ansCol = -1, dir = -1;
	int dr[8] = { 0,0,1,-1,1,1,-1,-1 };
	int dc[8] = { 1,-1,0,0,1,-1,1,-1 };

	for (int i = 0;i < rowSize;i++) {
		for (int j = 0;j < colSize;j++) {
			for (int d = 0;d < 8;d++) {
				int curR = i;
				int curC = j;
				int matched = 0;
				bool isStep = true;
				for (int k = 0;k < wordSize && isStep;k++) {
					if (curR < 0 || curR >= rowSize || curC < 0 || curC >= colSize) {
						isStep = false;
					}
					else if (matrix[curR][curC] != word[k]) {
						isStep = false;
					}
					else {
						matched++;
						curR += dr[d];
						curC += dc[d];
					}
				}
				if (matched == wordSize && !found) {
					found = true;
					ansCol = j;
					ansRow = i;
					dir = d;
				}
			}
		}
	}
	if (found) {
		cout << "Word found at Row " << ansRow << " and Coloumn " << ansCol << endl;
		cout << "Direction: ";
		if (dir == 0)
			cout << "Left to right" << endl;
		else if (dir == 1)
			cout << "Right to left" << endl;
		else if (dir == 2)
			cout << "Top to bottom" << endl;
		else if (dir == 3)
			cout << "Bottom to top" << endl;
		else if (dir == 4)
			cout << "Top left to Bottom right" << endl;
		else if (dir == 5)
			cout << "Top right to Bottom left" << endl;
		else if (dir == 6)
			cout << "Bottom left to Top right" << endl;
		else if (dir == 7)
			cout << "Bottom right to Top left" << endl;

	}
	else {
		cout << "Not found" << endl;
	}
}

void problem3() {
	int matrix[10][10] = { {0} };
	int rowSize = 0, colSize = 0;
	cout << "Use this as input (def case) \n";
	cout << "3 4 1 2 3 4 5 6 7 8 9 10 11 12\n\n";

	takeInputMatrix(matrix, rowSize, colSize);

	int left = 0, top = 0, bottom = rowSize - 1, right = colSize - 1;
	int c = 0, total = rowSize * colSize;
	// c is count of printed characters
	cout << "Spiralllyyy! : \n";
	while (c < total) {

		for (int i = left; i <= right && c <total; i++) {
			cout << matrix[top][i] << " ";
			c++;
		}

		top++;
		for (int i = top; i <= bottom && c < total; i++) {
			cout << matrix[i][right] << " ";
			c++;
		}
		right--;


		for (int i = right; i >= left && c < total; --i) {
			cout << matrix[bottom][i] << " ";
			c++;
		}
		bottom--;

		for (int i = bottom; i >= top && c < total; --i) {
			cout << matrix[i][left] << " ";
			c++;
		}
		left++;
	}
	cout << endl;
}

void problem2() {
	int matrix[10][10] = { {0} };
	int size = 0;
	cout << "Use this as input (def case) \n";
	cout << "3 1 2 3 4 5 6 7 8 9 \n\n";

	takeInputMatrix(matrix, size, size);

	char key = 'c';

	while (key != 's') {
		system("cls");
		cout << "Press 's' to stop, 'r' to rotate:\n";
		if (key == 'r') {
			// transpose
			for (int i = 0; i < size; i++) {
				for (int j = 0; j < size; j++) {
					if (i < j) {
						int t = matrix[i][j];
						matrix[i][j] = matrix[j][i];
						matrix[j][i] = t;
					}

				}
			}
			for (int i = 0; i < size; i++) {
				int left = 0, right = size - 1;
				while (left < right) {
					int t = matrix[i][left];
					matrix[i][left] = matrix[i][right];
					matrix[i][right] = t;
					left++; right--;
				}
			}

		}
		outputMatrix(matrix, size, size);
		cin >> key;
	}

}

void problem4() {
	int matrixA[10][10] = { {0} };
	int rA = 0, cA = 0;

	cout << "Use this as input (def case) \n";
	cout << "4 5 1 2 -1 -4 -20 -8 -3 4 2 1 3 8 10 1 3 -4 -1 1 7 -6\n\n";
	// inputs
	cout << "Matrix:\n";
	takeInputMatrix(matrixA, rA, cA);


	int i = 0, j = 0;
	int k = 0, l = 0;
	int foundAtRow = 0, foundAtCol = 0;
	int maxSum = 0;

	for (int up = 0; up < rA; up++) {
		for (int left = 0; left < cA; left++) {
			for (int down = up; down < rA; down++) {
				for (int right = left; right < cA; right++) {
					
					int sum = 0;
					for (int i = up; i <= down; i++) {
						for (int j = left; j <= right; j++) {
							sum += matrixA[i][j];
						}
					}

					if (sum > maxSum) {
						i = left; j = up;
						k = right; l = down;
						maxSum = sum;
					}
				}
			}
		}
	}

	cout << "\nMax Sum is: " << maxSum;
	cout << "\nTop left coord is: (" << i << ", " << j << ") ";
	cout << "\nBottom right coord is: (" << k << ", " << l << ") ";
}

void problem1() {
	int matrixA[10][10] = { {0} };
	int matrixB[10][10] = { {0} };
	int rA = 0, rB = 0, cA = 0, cB = 0;

	cout << "Use this as input (def case) \n";
	cout << "4 5 1 2 3 4 5 6 7 8 9 1 2 3 4 5 6 7 8 9 1 2 2 2 8 9 4 5\n\n";
	// inputs
	cout << "Matrix A:\n";
	takeInputMatrix(matrixA, rA, cA);

	cout << "Matrix B:\n";
	takeInputMatrix(matrixB, rB, cB);

	int i = 0, j = 0;
	int k = 0, l = 0;
	int foundAtRow = 0, foundAtCol = 0;
	bool isSubMatrix = false;

	while (i < rA && !isSubMatrix) {
		j = 0;
		while (j < cA) {
			cout << " (" << matrixA[i][j] << ", " << matrixB[k][l] << ")";

			if (matrixA[i][j] == matrixB[k][l]) {
				foundAtCol = i;
				foundAtRow = j;
				isSubMatrix = true;
				k = 0;
				cout << "y";
				while (k < rB) {
					l = 0;
					while (l < cB) {
						if (matrixA[i + k][j + l] != matrixB[k][l]) {
							isSubMatrix = false;
						}
						l++;
					}
					k++;
				}
			}
			else
				cout << "n";
			j++;
		}
		cout << "\n";
		i++;
	}
	if (isSubMatrix) {
		cout << "\n\nSubmatrix found at col: " << foundAtRow << ", row: " << foundAtCol << "\n";
	}
	else {
		cout << "\n\nSubmatrix not found err;";
	}
}

void outputMatrix(int matrix[10][10], int rowSize, int colSize) {
	cout << "Output: \n";
	for (int i = 0; i < rowSize; i++) {
		for (int j = 0; j < colSize; j++) {
			cout << matrix[i][j];
		}
		cout << "\n";
	}
}

void takeInputMatrix(int matrix[10][10], int& rowSize, int& colSize) {
	rowSize = 0; colSize = 0;

	while (rowSize < 1 || rowSize > 10) {
		cout << "Enter row count of Matrix (1 to 10):";
		cin >> rowSize;
	}
	while (colSize < 1 || colSize > 10) {
		cout << "Enter col count of Matrix  (1 to 10):";
		cin >> colSize;
	}
	cout << "Enter matrix:\n";
	for (int i = 0; i < rowSize; i++) {
		for (int j = 0; j < colSize; j++) {
			cin >> matrix[i][j];
		}

	}
}
void takeInputMatrix0or1(int matrix[10][10], int& rowSize, int& colSize) {
	rowSize = 0; colSize = 0;

	while (rowSize < 1 || rowSize > 10) {
		cout << "Enter row count of Matrix (1 to 10):";
		cin >> rowSize;
	}
	while (colSize < 1 || colSize > 10) {
		cout << "Enter col count of Matrix  (1 to 10):";
		cin >> colSize;
	}
	cout << "Enter matrix:\n";
	for (int i = 0; i < rowSize; i++) {
		for (int j = 0; j < colSize; j++) {
			cin >> matrix[i][j];
			if (matrix[i][j] != 0 && matrix[i][j] != 1) {
				cout << "Err: enter 1 or 0 only\n";
				j--;
			}
		}

	}
}

void takeInputMatrix(char matrix[10][10], int& rowSize, int& colSize) {
	rowSize = 0; colSize = 0;

	while (rowSize < 1 || rowSize > 10) {
		cout << "Enter row count of Matrix (1 to 10):";
		cin >> rowSize;
	}
	while (colSize < 1 || colSize > 10) {
		cout << "Enter col count of Matrix  (1 to 10):";
		cin >> colSize;
	}
	cout << "Enter matrix (char):\n";
	for (int i = 0; i < rowSize; i++) {
		for (int j = 0; j < colSize; j++) {
			cin >> matrix[i][j];
		}

	}
}
