# include <stdio.h>

void inner(){
	int a = 1;
	printf("inner: a is at  %p\n",(void*)&a);

}

void outer(){
	int b = 2;
	printf("outer: b is at %p\n",(void*)&b);
	inner();
}

int main(){
	int c = 3;
	printf("main: c is at %p\n",(void*)&c);
	outer();
	return 0;
}
