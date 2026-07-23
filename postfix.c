#include<stdio.h>
#include<ctype.h>
#include<math.h>

char stack[100];
int top=-1;

void push(char x)
{
stack[++top]=x;
}

char pop()
{
return stack[top--];
}

int precedence(char x)
{
if(x=='(')
return 0;
if(x=='+'||x=='-')
return 1;
if(x=='*'||x=='/')
return 2;
if(x=='^')
return 3;
return -1;
}

int main()
{
char infix[100],postfix[100];
int i=0,j=0;

printf("Enter Infix Expression: ");
scanf("%s",infix);

while(infix[i]!='\0')
{
if(isalnum(infix[i]))
{
postfix[j++]=infix[i];
}
else if(infix[i]=='(')
{
push(infix[i]);
}
else if(infix[i]==')')
{
while(stack[top]!='(')
{
postfix[j++]=pop();
}
pop();
}
else
{
while(top!=-1)
{
if(precedence(stack[top])>precedence(infix[i]))
postfix[j++]=pop();
else if(precedence(stack[top])==precedence(infix[i])&&infix[i]!='^')
postfix[j++]=pop();
else
break;
}
push(infix[i]);
}
i++;
}

while(top!=-1)
{
postfix[j++]=pop();
}

postfix[j]='\0';

printf("Postfix Expression = %s\n",postfix);

int valueStack[100];
int valueTop=-1;
int op1,op2,result;

i=0;

while(postfix[i]!='\0')
{
if(isdigit(postfix[i]))
{
valueStack[++valueTop]=postfix[i]-'0';
}
else if(postfix[i]=='+'||postfix[i]=='-'||postfix[i]=='*'||postfix[i]=='/'||postfix[i]=='^')
{
op2=valueStack[valueTop--];
op1=valueStack[valueTop--];

switch(postfix[i])
{
case '+':
result=op1+op2;
break;
case '-':
result=op1-op2;
break;
case '*':
result=op1*op2;
break;
case '/':
result=op1/op2;
break;
case '^':
result=(int)pow(op1,op2);
break;
}

valueStack[++valueTop]=result;
}
i++;
}

if(isdigit(postfix[0]))
printf("Result = %d\n",valueStack[valueTop]);

return 0;
}




    
