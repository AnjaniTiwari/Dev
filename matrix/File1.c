#include <stdio.h>




void rotate(int(*arr)[3]) {
	int i = 0, j = 1, t, next;
	while(i < 2) {
		next = i + 1;
		while(j < 3) {
			t = arr[i][j];
			arr[i][j] = arr[next][i];
			arr[next][i] = t;
			j++;
			next++;
		}
		i++;
		j--;
	}
	i = 0, j = 0;
	while(i < 3) {
		t = arr[i][j];
		arr[i][j] = arr[i][j+2];
		arr[i][j+2] = t;
		i++;
	}
}

void rotate_new(int(*arr)[3]) {
	int i = 1, j = 0, t;
	while(j < 2) {
		t = arr[i][j];
		arr[i][j] = arr[j][i];
		arr[j][i] = t;
		i < 2 ? i++ : j++;
	}
	i = 0, j = 0;
	while(i <= 2) {
		t = arr[i][j];
		arr[i][j] = arr[i][2];
		arr[i][2] = t;
		i++;
	}
}

int main() {
	int arr[][3] = 	{ 	{1, 2, 3},
						{4, 5, 6},
						{7, 8, 9}
					};

	rotate_new(arr);


	getch();
	return 0;
}
