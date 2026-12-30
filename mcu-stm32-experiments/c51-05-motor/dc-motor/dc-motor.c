#include<reg51.h>
sbit inl=P2^0;
void delay( int n)
{
	int i,j;
	for(i=0;i<=n;i++){
		for(j=0;j<=120;j++){
			}
		}
}
void motor()
{
	inl=1;
	delay(10);
	inl=0;
	delay(40);

}
void main()
{
	while (1)motor();
	
}