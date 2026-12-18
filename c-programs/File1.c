#include <stdio.h>

//1.
//int main() {
//	int num;
//	printf("Enter a number: ");
//	scanf("%d", &num);
//	if(num > 0)
//		printf("Positive.");
//	else
//		printf("Non-Positive.");
//	getch();
//	return 0;
//}

////2.
//int main() {
//	int num;
//	printf("Enter a number: ");
//	scanf("%d", &num);
//	if(num%5 == 0)
//		printf("%d is divisible by 5.", num);
//	else
//		printf("%d is not divisible by 5.", num);
//	getch();
//	return 0;
//}
////3.
//int main() {
//	int num;
//	printf("Enter a number: ");
//	scanf("%d", &num);
//	if(num%2 == 0)
//		printf("%d is even no.", num);
//	else
//		printf("%d is odd no.", num);
//	getch();
//	return 0;
//}
//4.
int main() {
	int num;
    int val;
	printf("Enter a number: ");
	scanf("%d", &num);
	//first method
//	val = num/2;
//	if(val == num*2)
//		printf("%d is even no.", num);
//	else
//		printf("%d is odd no.", num);
	//second method
	if((num&1) == 0)
		printf("%d is even no.", num);
	else
		printf("%d is odd no.", num);
	getch();
	return 0;
}
