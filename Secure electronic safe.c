#include<reg51.h>

int password=1357;
int attempt=0,p=0;

#define lcd P1
sbit m1=P0^0;
sbit m2=P0^1;
sbit m3=P0^2;
sbit m4=P0^3;
sbit red=P2^3;
sbit green=P2^4;
sbit c0=P2^5;
sbit c1=P2^6;
sbit c2=P2^7;
sbit r0=P3^0;
sbit r1=P3^1;
sbit r2=P3^2;
sbit r3=P3^3;
sbit rs=P3^5;
sbit rw=P3^6;
sbit en=P3^7;

void delay(int d)
{
 int i;
 for(i=0;i<=d;i++);
}

void unlock()
{
 int u;
 for(u=0;u<2;u++)
 {
  m1=1;m2=0;m3=0;m4=0;delay(2000);
  m1=0;m2=1;m3=0;m4=0;delay(2000);
  m1=0;m2=0;m3=1;m4=0;delay(2000);
  m1=0;m2=0;m3=0;m4=1;delay(2000);
 }
}

void lock()
{
  int l;
  for(l=0;l<2;l++)
  {
   m1=0; m2=0; m3=0; m4=1; delay(2000);
   m1=0; m2=0; m3=1; m4=0; delay(2000);
   m1=0; m2=1; m3=0; m4=0; delay(2000);
   m1=1; m2=0; m3=0; m4=0; delay(2000);
  }
}

void cmd(char a)
{
 lcd=a;
 rs=0;
 rw=0;
 en=1;
 delay(1000);
 en=0;
}

void dat(char b)
{
 lcd=b;
 rs=1;
 rw=0;
 en=1;
 delay(1000);
 en=0;
}

void lcd_init()
{
 cmd(0x38);
 cmd(0x01);
 cmd(0x06);
 cmd(0x0C);
}

void print(char *s)
{
 while(*s)
 {
  dat(*s++);
 }
}

void pass(unsigned char ps)
{
 dat('*');
 p = (p*10) + (ps-'0');
}

void check()
{
 if(p==password)
 {
  attempt=0;
  cmd(0xC1);
  print("--DOOR OPENED--");
  cmd(0x91);
  print("Access granted  ");
  cmd(0xD2);
  print("   WELCOME    "); 
  green=1;
  unlock();
 }
 else 
 {
  attempt++;
  if(attempt>=3)
  {
   	cmd(0x01);
    cmd(0x81);
    print("ELECTRONIC SAFE");
	cmd(0xC0);
	print(" ACCESS BLOCKED ");
	cmd(0x90);
	print("You have Entered");
	cmd(0xD0);
	print("   3 Wrong pass ");
    while(1)
	{
	 red=1;
	 delay(10000);
	 red=0;
	 delay(10000);
	}
  } 
  else
  {
   red=1;
   delay(10000);
   red=0;
   p=0;
   cmd(0x01);
   cmd(0x81);
   print("ELECTRONIC SAFE");
   cmd(0xC1);
   print("   Wrong pass   ");
   delay(32000);
   cmd(0xC1);
   print("--DOOR LOCKED--");
   cmd(0x91);
   print(" Access denied   ");
   delay(32000);
   cmd(0x91);
   print("Enter password");
   cmd(0XD6);
  }
 }
}

void keypad()
{
  c0=c1=c2=1;
  r0=0;r1=r2=r3=1;
  if(c0==0)
  {
   while(c0==0);
   pass('1');
  }
   else if(c1==0)
   {
    while(c1==0);
	pass('2');
   }
   else if(c2==0)
   {
    while(c2==0);
	pass('3');
   }
  r1=0;r0=r2=r3=1;
  if(c0==0)
  {
   while(c0==0);
   pass('4');
  }
   else if(c1==0)
   {
    while(c1==0);
	pass('5');
   }
   else if(c2==0)
   {
    while(c2==0);
	pass('6');
   }
  r2=0;r0=r1=r3=1;
  if(c0==0)
  {
   while(c0==0);
   pass('7');
  }
   else if(c1==0)
   {
    while(c1==0);
	pass('8');
   }
   else if(c2==0)
   {
    while(c2==0);
	pass('9');
   }
  r3=0;r0=r1=r2=1;
  if(c0==0)
  {
  if((attempt==0) && (green==1))
  {
   while(c0==0);
   green=red=p=attempt=0;
   lock();
   cmd(0x01);
   cmd(0x81);
   print("ELECTRONIC SAFE");
   cmd(0xC1);
   print("--DOOR LOCKED--");
   cmd(0x91);
   print("Enter password");
   cmd(0XD6);
  }
  }
   else if(c1==0)
   {
    while(c1==0);
	pass('0');
   }
   else if(c2==0)
   {
    while(c2==0);
	if((green==0) && (p!=0))
	{
	check();
	}
   }
}

void main()
{
 lcd_init();
 m1=m2=m3=m4=green=red=0;
 cmd(0x81);
 print("ELECTRONIC SAFE");
 cmd(0xC1);
 print("--DOOR LOCKED--");
 cmd(0x91);
 print("Enter password");
 cmd(0XD6);
  while(1)
  {
  keypad();
  }
}
