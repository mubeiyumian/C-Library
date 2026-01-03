#include<iostream>
#include<string.h>
#include<fstream>	//文件流 
#include<conio.h>
#include<stdlib.h>
#include<iomanip>	//输出格式控制 
#include<Windows.h>	//获取控制台时间 
using namespace std;

int user_address;		//全局变量存储当前用户地址 
char file_name[20];		//全局变量存储用户文件名 
char head_password[20];		//全局变量存储用户密码 

#define OK 0
#define MAXSIZE 100

typedef int Status;
typedef int Elemtype;

//书籍信息结构体 
typedef struct{
	char ibsn[20];//书号 
	char name[40];//书名 
	char place[20];//图书馆藏书点 
	int resever;//图书剩余数量 
	char now[20];//图书目前状态 
	int time;//图书入库时间 or 读者借阅时间 
}book;

//图书信息单链表 
typedef struct LNode{
	book data;
	int length;
	struct LNode *next;
}LNode,*List;

//用户信息 
typedef struct{
	char n[20];		//账号 
	char m[20];		//密码 
}login_message;

typedef struct{
	login_message *data;
	int num;
}SqList;

//初始化图书馆书籍
Status init_List(List &L);			//初始化链表 
Status input_List(List &L);			//对链表录入信息 

//初始化账号信息
Status init_SqList(SqList &S);		//初始化顺序表 
Status input_SqList(SqList &S);		//对顺序表录入信息 
 
//登录功能函数
Status login(List &L,SqList &S);									//登录界面显示 
Status ifthrough(List &L,SqList &S,char user[],char password[]);	//判断用户类型 
Status login_enroll(SqList &S);										//新用户注册 

//用户功能函数
void menu_user();									//用户菜单 
int usersystem(List &L,SqList &S,int n);			//用户系统 
Status user_search(List L);						//用户检索书籍 
LNode *user_borrow(List &L,List &L_1,List &temp);	//用户借阅书籍 
Status user_backbook(List &L,List &L_1); 			//用户归还书籍 
void user_order(List &L_1);							//对书籍按日期升序排序 
Status user_message(List L_1);						//用户信息
LNode *user_input(List &L_1,SqList &S);				//用户信息 

//管理员功能函数
void menu_manage();					//管理员菜单 
int managesystem(List &L,int n);	//管理员系统 
Status outputList(List L);			//输出后台文件 
Status manage_insert(List &L);		//图书入库 
Status manage_change(List &L);		//图书修改 
Status m_change_place(List &L);		//子功能--存放地点 
Status m_change_resever(List &L);		//子功能--图书数量 
Status m_change_now(List &L);			//子功能--图书状态 
Status manage_delete(List &L);		//图书出库

//系统功能完成后对后台文件进行更新
Status file_output_user(List &L_1,SqList &S);		//用户后台文件更新 
Status file_output_manage(List L);					//管理员后台文件更新 
Status file_output_user_message(SqList &S);			//后台用户账号更新 
 

int main(void)
{
	List L;
	SqList S;
	if(init_List(L)){
		cout<<"创建链表失败！";
		return 0;
	}
	if(init_SqList(S)){
		cout<<"创建顺序表失败！";
		return 0;
	}
	input_List(L);
	input_SqList(S);
	while(true){
		system("cls");
		login(L,S);
		file_output_user_message(S);
	}
	return 0;
}


//初始化图书馆书籍

//初始化链表 
Status init_List(List &L)
{
	L=new LNode;
	if(!L){
		cout<<"ERROR";
		exit(-1);	 
	}
	L->next=NULL;
	L->length=0;
	return OK;
}

//链表信息导入
//对链表进行后台文件录入 
Status input_List(List &L)
{
	List p,r;
	r=L;
	fstream file;
	file.open("data.txt");
	if(!file){
		cout<<"ERROR";
		exit(-1);
	}
	while(!file.eof()){	//循环方式录入数据,尾插法 
		p=new LNode;
		file>>p->data.ibsn>>p->data.name>>p->data.place>>p->data.resever>>p->data.now>>p->data.time;
		p->next=NULL;
		r->next=p;
		r=p;
		L->length++;
	}
	file.close();
	return OK;
}


//初始化所有账户信息
Status init_SqList(SqList &S)
{
	S.data=new login_message[MAXSIZE];
	if(!S.data){
		cout<<"账户初始化失败！";
		exit(-1);
	}
	S.num=0;
	return OK;
}

//将后台账号信息录入顺序表 
Status input_SqList(SqList &S)
{
	int i=0;
	fstream file;
	file.open("user.txt");
	while(!file.eof()){
		file>>S.data[i].n>>S.data[i].m;
		i++;
		S.num++;
	}
	file.close();
	return OK;
}


//登录全部功能

//登录初始界面 
Status login(List &L,SqList &S)
{
	char user[10],password[10];
	cout<<"\t\t-----------登录界面------------\t\t"<<endl;
	cout<<"\t\t账号：";
	cin>>user;
	cout<<"\t\t密码：";
	cin>>password;
	ifthrough(L,S,user,password);
	return 0;
}

//判断登录身份 
Status ifthrough(List &L,SqList &S,char user[],char password[])
{
	int n,i;
	char str2[20]="20231206";
	char str22[20]="library";
	for(i=0;i<S.num;i++){			//找到用户 
		if(strcmp(user,S.data[i].n)==0){
			break;
		}
	}
	if(strcmp(user,S.data[i].n)==0){
		if(strcmp(password,S.data[i].m)==0){
			user_address=i;
			strcpy(file_name,S.data[user_address].n);		//作为全局变量，存储用户当前地址user_address 
			strcat(file_name,".txt");
			menu_user();
			cin>>n;
			usersystem(L,S,n);	//确认用户，进入用户系统 
		}else{
			cout<<"密码错误！";
		}
	}else if(strcmp(user,str2)==0){
		if(strcmp(password,str22)==0){
			menu_manage();
			cin>>n;
			managesystem(L,n);		//确认管理员，进入管理员系统 
		}else{
			cout<<"密码错误！";
		}
	}else{
		cout<<"用户不存在！请注册！";
		user_address=login_enroll(S);		//新用户注册 
		strcpy(file_name,S.data[user_address].n);
		strcat(file_name,".txt");			//创建新用户后台文件 
		fstream file;
		file.open(file_name,ios::app);
		file<<S.data[user_address].m;
		file.close();
		menu_user();
		cin>>n;
		usersystem(L,S,n);					//用户注册成功，进入用户系统 
	}
	return OK;
}

//登录时未注册用户先注册 
Status login_enroll(SqList &S)
{
	getch();
	system("cls");
	int i,j;
	char enroll_user[20],enroll_password[20];
	for(i=0;i<S.num;i++);
	j=i;
	cout<<"\t\t------------------------------"<<endl;
	cout<<"\t\t请输入学号或者教工号进行注册：";
	cin>>enroll_user;
	cout<<"\t\t请设置密码：";
	cin>>enroll_password;
	strcpy(S.data[j].n,enroll_user);
	strcpy(S.data[j].m,enroll_password);
	S.num++;
	cout<<"注册成功！"<<endl;
	getch();
	return j;
}


//用户全部功能

//当前用户后台信息录入
LNode *user_input(List &L_1,SqList &S)
{
	List p,r;
	r=L_1;
	fstream file;	//文件录入 
	file.open(file_name,ios::in);		//只读模式打开 
	if(!file){
		cout<<"ERROR";
		exit(-1);
	}
	file>>head_password;
	while(!file.eof()){
		p=new LNode;
		file>>p->data.ibsn>>p->data.name>>p->data.time;
		p->next=NULL;
		r->next=p;
		r=p;
		L_1->length++;
	}
	file.close();
	return r;	//返回当前指针所在位置 
}

//用户菜单 
void menu_user()
{
	system("cls");
	cout<<"\t\t---------欢迎使用自助借阅管理系统----------\t\t"<<endl;
	cout<<"\t\t-----------1.图  书  检  索    ------------\t\t"<<endl;
	cout<<"\t\t-----------2.图  书  借  阅    ------------\t\t"<<endl;
	cout<<"\t\t-----------3.图  书  归  还    ------------\t\t"<<endl;
	cout<<"\t\t-----------4.借  阅  排  序    ------------\t\t"<<endl;
	cout<<"\t\t-----------5.个  人  信  息    ------------\t\t"<<endl;
	cout<<"\t\t-----------6.修  改  密  码    ------------\t\t"<<endl;
	cout<<"\t\t-----------0.退  出  系  统    ------------\t\t"<<endl;
	cout<<"\t\t请选择：";
}

//用户系统 
int usersystem(List &L,SqList &S,int n)
{
	char str[4]="Y",str1[4]="Y";
	List L_1,temp,p,s;	//temp作为临时指针 
	init_List(L_1);
	s=user_input(L_1,S);	//s用于存放用户借阅书籍的最后一个地址 
	if(L_1->length==0){		//若无借阅书籍，则指向头指针 
		p=L_1->next;
		temp=L_1;
	}else{					//若存在借阅书籍，则指向书籍最后一个地址 
		p=s->next;
		temp=s;
	}
	while(n){
		switch(n){
			case 1: user_search(L);
					break;
			case 2: strcpy(str,str1);
					while(strcmp(str,"Y")==0 || strcmp(str,"y")==0){
						temp=user_borrow(L,L_1,temp);
						cout<<"是否继续进行借阅：(Y or N) :";
						cin>>str;
					}
					break;
			case 3: strcpy(str,str1);
					while(strcmp(str,"Y")==0 || strcmp(str,"y")==0){
						user_backbook(L,L_1);
						cout<<"是否继续归还书籍：(Y or N) :";
						cin>>str; 
					}
					break;
			case 4: user_order(L_1);
					break;
			case 5: user_message(L_1);
					break;
			case 6: char change_password[20];
					cout<<"\t\t请输入原密码：";
					cin>>change_password;
					if(strcmp(change_password,S.data[user_address].m)==0){
						cout<<"\t\t请输入修改后密码：";
						cin>>change_password;
						strcpy(S.data[user_address].m,change_password);
						strcpy(head_password,S.data[user_address].m);
						cout<<"\t\t修改成功！";
					}else{
						cout<<"\t\t密码错误！";
					}
					break;
			default: break;
		}
		getch();
		menu_user();
		cin>>n;
	}
	file_output_user(L_1,S);	//对用户执行完所有操作之后对后台文件进行更新 
	return 0;
}

//用户对书籍进行检索 
Status user_search(List L)
{
	char ch[20];
	int n,flag=0;
	List p,q,r;
	p=L->next;
	cout<<"请输入要查找书籍："<<endl;
	cout<<"请选择1.IBSN||2.书籍名称：";
	cin>>n;
	if(n==1){
		cout<<"请输入IBSN：";
		cin>>ch;
		while(p){			//循环指针方式进行查找 
			if(strcmp(p->data.ibsn,ch)==0){
				cout<<std::left<<setw(20)<<"IBSN"<<setw(30)<<"书籍名称"<<setw(15)<<"书籍地点"<<setw(15)<<"书籍数量"<<setw(10)<<"当前状态"<<endl;
				cout<<std::left<<setw(20)<<p->data.ibsn<<setw(30)<<p->data.name<<setw(15)<<p->data.place<<setw(15)<<p->data.resever<<setw(10)<<p->data.now<<endl;
				flag=1;
				break;
			}
			p=p->next;
		}
	}else if(n==2){
		cout<<"请输入书籍名称：";
		cin>>ch;
		while(p){		//循环指针方式进行查找 
			if(strcmp(p->data.name,ch)==0){
				cout<<std::left<<setw(20)<<"IBSN"<<setw(30)<<"书籍名称"<<setw(10)<<"书籍地点"<<setw(10)<<"书籍数量"<<setw(20)<<"当前状态"<<endl;
				cout<<std::left<<setw(20)<<p->data.ibsn<<setw(30)<<p->data.name<<setw(10)<<p->data.place<<setw(10)<<p->data.resever<<setw(20)<<p->data.now<<endl;
				flag=1;
				break;
			}
			p=p->next;
		}
	}
	if(flag==0){
		cout<<"未找到该书籍！"<<endl;
	}
	return OK;
}

//用户借阅书籍 
LNode *user_borrow(List &L,List &L_1,List &temp)
{
	SYSTEMTIME time_t;			/*	获取控制台	*/ 
	GetLocalTime(&time_t);		/*	当前时间	*/ 
	char ch[20];
	int n,flag=0;
	List p,s,t;
	t=temp;		//获取当前指针位置 
	p=L->next;
	cout<<"请输入借阅书籍："<<endl;
	cout<<"1.按IBSN检索||2.按书籍名称检索"<<endl;
	cin>>n;
	if(n==1){
		cout<<"请输入IBSN：";
		cin>>ch;
		while(p){		//循环指针方式进行查找 
			if(strcmp(p->data.ibsn,ch)==0){
				if(strcmp(p->data.now,"不可借")==0){
					cout<<"借阅失败！改书籍暂未开放借阅！"<<endl;
					flag=1;
					break;
				}else if(p->data.resever<1){
					cout<<"当前书籍已全部借出，请等待！"<<endl;
					flag=1;
					break;
				}
				s=new LNode;
				strcpy(s->data.ibsn,p->data.ibsn);
				strcpy(s->data.name,p->data.name);
				strcpy(s->data.place,p->data.place);
				s->data.resever=p->data.resever;
				strcpy(s->data.now,p->data.now);
				s->data.time=time_t.wYear*10000+time_t.wMonth*100+time_t.wDay;
				t->next=s;
				s->next=NULL;
				temp=s;
				p->data.resever=p->data.resever-1;
				cout<<"借阅成功！"<<endl;
				flag=1;
				break;
			}
			p=p->next;
		}
	}else if(n==2){
		cout<<"请输入书籍名称：";
		cin>>ch;
		while(p){		//循环指针方式进行查找 
			if(strcmp(p->data.name,ch)==0){
				if(strcmp(p->data.now,"不可借")==0){
					cout<<"借阅失败！改书籍暂未开放借阅！"<<endl;
					flag=1;
					break;
				}else if(p->data.resever<1){
					cout<<"当前书籍已全部借出，请等待！"<<endl;
					flag=1;
					break;
				}
				s=new LNode;
				strcpy(s->data.ibsn,p->data.ibsn);
				strcpy(s->data.name,p->data.name);
				strcpy(s->data.place,p->data.place);
				s->data.resever=p->data.resever;
				strcpy(s->data.now,p->data.now);
				s->data.time=time_t.wYear*10000+time_t.wMonth*100+time_t.wDay;
				t->next=s;
				s->next=NULL;
				p->data.resever=p->data.resever-1;
				cout<<"借阅成功！"<<endl;
				flag=1;
				break;
			}
			p=p->next;
		}
	}
	if(flag==0){
		cout<<"输入IBSN错误或者书籍名称错误！"<<endl;
	}
	return temp;
}

//用户归还书籍 
Status user_backbook(List &L,List &L_1)
{
	int flag=0;
	char ch[20];
	int n;
	List p,q,r;
	r=L_1;
	p=L_1->next;
	cout<<"请输入要归还的书籍："<<endl;
	cout<<"1.IBSN||2.书籍名称"<<endl;
	cin>>n;
	if(n==1){
		cout<<"请输入IBSN：";
		cin>>ch;
		while(p){		//循环指针方式进行查找 
			if(strcmp(p->data.ibsn,ch)==0){
				q=p;
				p=p->next;
				r->next=p;
				delete q;		//释放该结点 
				cout<<"书籍归还成功！"<<endl;
				L_1->length--;
				flag=1;
				break;
			}
			r=r->next;
			p=p->next;
		}
	}else if(n==2){
		cout<<"请输入书籍名称：";
		cin>>ch;
		while(p){		//循环指针方式进行查找 
			if(strcmp(p->data.name,ch)==0){
				q=p;
				p=p->next;
				r->next=p;
				delete q;		//释放该结点 
				cout<<"书籍归还成功！"<<endl;
				L_1->length--;
				flag=1;
				break;
			}
			p=p->next;
		}
	}
	if(flag==0){
		cout<<"输入IBSN错误或者书籍名称错误！"<<endl;
	}
	return OK;
}

//对用户所有借阅书籍按日期升序排序 
void user_order(List &L_1)
{
	
	LNode *order;
	order=new LNode;	//临时存放的结点 
	int i,j;
	List p,q,r;
	r=L_1->next;
	p=L_1->next;
	//冒泡排序 
	for(i=0;i<L_1->length-1;i++){
		q=NULL;
		q=L_1->next;	//每一次新的循环，将指针q指向头节点，方便后续p指针重新进行循环 
		for(j=0;j<L_1->length-i-1;j++){
			if(p->data.time>p->next->data.time){
				order->data=p->data;	//交换结点之间的数据 
				p->data=p->next->data;
				p->next->data=order->data;
			}
			p=p->next;
		}
		p=q;
	}
	cout<<"执行已完成！"<<endl;
}

//输出当前用户所有借阅书籍 
Status user_message(List L_1)
{
	List p;
	p=L_1->next;
	cout<<std::left<<setw(20)<<"书号"<<setw(30)<<"书名"<<setw(20)<<"借书日期"<<endl;
	while(p){
		cout<<std::left<<setw(20)<<p->data.ibsn<<setw(30)<<p->data.name<<setw(20)<<p->data.time<<endl;
		p=p->next;
	} 
}


//管理员全部功能


//管理员菜单 
void menu_manage()
{
	system("cls");
	cout<<"\t\t---------欢迎使用自助借阅管理系统----------\t\t"<<endl;
	cout<<"\t\t-----------1.图  书  查  询    ------------\t\t"<<endl;
	cout<<"\t\t-----------2.图  书  入  库    ------------\t\t"<<endl;
	cout<<"\t\t-----------3.图  书  修  改    ------------\t\t"<<endl;
	cout<<"\t\t-----------4.图  书  出  库    ------------\t\t"<<endl;
	cout<<"\t\t-----------0.退  出  系  统    ------------\t\t"<<endl;
	cout<<"\t\t请选择：";
}

//管理员系统 
int managesystem(List &L,int n)
{
	char str[4]="Y",str1[4]="Y";
	while(n){
		switch(n){
			case 1: outputList(L);
					break;
			case 2: strcpy(str,str1);
					while(strcmp(str,"Y")==0 ||strcmp(str,"y")==0){
						manage_insert(L);
						cout<<"请确认是否继续：(Y or N) :";
						cin>>str; 
					}
					break;
			case 3: manage_change(L);
					break;
			case 4: strcpy(str,str1);
					while(strcmp(str,"Y")==0 || strcmp(str,"y")==0){
						manage_delete(L);
						cout<<"请确认是否继续：(Y or N) :";
						cin>>str;	
					}
					break;
			default: break;
		}
		getch();
		menu_manage();
		cin>>n;
	}
	file_output_manage(L);		//对管理员执行完所有操作之后对后台文件进行更新 
	return OK;
}

//管理员输出所有书籍 
Status outputList(List L)
{
	List p;
	p=L->next;
	//采用左对齐的方式输出 
	cout<<std::left<<setw(20)<<"书号"<<setw(30)<<"书名"<<setw(10)<<"地点"<<setw(10)<<"数量"<<setw(10)<<"状态"<<setw(20)<<"入库日期"<<endl;
	while(p){
		cout<<std::left<<setw(20)<<p->data.ibsn<<setw(30)<<p->data.name<<setw(10)<<p->data.place<<setw(10)<<p->data.resever<<setw(10)<<p->data.now<<setw(20)<<p->data.time<<endl;
		p=p->next;
	} 
	return OK;
}

//管理员入库书籍 
Status manage_insert(List &L)
{
	SYSTEMTIME time_t;		/*	获取控制台	*/ 
	GetLocalTime(&time_t);	/* 	当前时间	*/ 
	int i;
	i=L->length;
	List p,r;
	p=L;
	while(i){	//通过循环找到最后一个结点 
		p=p->next;
		--i;
	}
	r=new LNode;
	cout<<std::left<<setw(3)<<"书号"<<"\t\t"<<setw(20)<<"书名"<<setw(10)<<"地点"<<setw(10)<<"数量"<<setw(10)<<"状态"<<endl; 
	cin>>r->data.ibsn>>r->data.name>>r->data.place>>r->data.resever>>r->data.now;
	r->data.time=time_t.wYear*10000+time_t.wMonth*100+time_t.wDay;
	p->next=r;
	r->next=NULL;
	L->length++;
	return OK;
}

//管理员修改功能 
Status manage_change(List &L)
{
	cout<<"\t\t----1.修改书籍地点------\t\t"<<endl;
	cout<<"\t\t----2.修改书籍数量------\t\t"<<endl;
	cout<<"\t\t----3.修改书籍状态------\t\t"<<endl;
	int n;
	cin>>n;
	switch(n){
		case 1: m_change_place(L);
				break;
		case 2: m_change_resever(L);
				break;
		case 3: m_change_now(L);
				break;
		default: break;
	}
	return OK;
}

//修改子功能


//修改书籍存放地点 
Status m_change_place(List &L)
{
	int flag=0;
	char ch[20];
	List p,q,r;
	p=L->next;
	cout<<"选择1.书籍IBSN||2.书籍名称"<<endl;
	int n;
	cin>>n;
	if(n==1){
		cout<<"请输入IBSN：";
		cin>>ch;
		while(p){		//指针循环方式查找 
			if(strcmp(p->data.ibsn,ch)==0){
				cout<<"请输入修改后地点：";
				cin>>p->data.place;
				cout<<"修改成功！"<<endl;
				outputList(L);
				flag=1;
				break;
			}
			p=p->next;
		}
	}else if(n==2){
		cout<<"请输入书籍名称：";
		cin>>ch;
		while(p){		//指针循环方式查找 
			if(strcmp(p->data.name,ch)==0){
				cout<<"请输入修改后地点：";
				cin>>p->data.place;
				cout<<"修改成功！"<<endl;
				outputList(L);
				flag=1;
				break;
			}
			p=p->next;
		}
	}
	if(flag==0){
		cout<<"输入IBSN错误或名称错误！"<<endl;
	}
	return OK;
}

//修改书籍存储数量 
Status m_change_resever(List &L)
{
	int flag=0;
	char ch[20];
	List p,q,r;
	p=L->next;
	cout<<"选择1.书籍IBSN||2.书籍名称"<<endl;
	int n;
	cin>>n;
	if(n==1){
		cout<<"请输入IBSN：";
		cin>>ch;
		while(p){		//指针循环方式查找 
			if(strcmp(p->data.ibsn,ch)==0){
				cout<<"请输入修改后数量：";
				cin>>p->data.resever; 
				cout<<"修改成功！"<<endl;
				outputList(L);
				flag=1;
				break;
			}
			p=p->next;
		}
	}else if(n==2){
		cout<<"请输入书籍名称：";
		cin>>ch;
		while(p){		//指针循环方式查找 
			if(strcmp(p->data.name,ch)==0){
				cout<<"请输入修改后数量：";
				cin>>p->data.resever;
				cout<<"修改成功！"<<endl;
				outputList(L);
				flag=1;
				break;
			}
			p=p->next;
		}
	}
	if(flag==0){
		cout<<"输入IBSN错误或名称错误！"<<endl;
	}
	return OK;
}

//修改书籍当前状态 
Status m_change_now(List &L)
{
	int flag=0;
	char ch[20];
	List p,q,r;
	p=L->next;
	cout<<"选择1.书籍IBSN||2.书籍名称"<<endl;
	int n;
	cin>>n;
	if(n==1){
		cout<<"请输入IBSN：";
		cin>>ch;
		while(p){		//指针循环方式查找 
			if(strcmp(p->data.ibsn,ch)==0){
				cout<<"请输入修改后状态：";
				cin>>p->data.now;
				cout<<"修改成功！"<<endl;
				outputList(L);
				flag=1;
				break;
			}
			p=p->next;
		}
	}else if(n==2){
		cout<<"请输入书籍名称：";
		cin>>ch;
		while(p){		//指针循环方式查找 
			if(strcmp(p->data.name,ch)==0){
				cout<<"请输入修改后状态：";
				cin>>p->data.now;
				cout<<"修改成功！"<<endl;
				outputList(L);
				flag=1;
				break;
			}
			p=p->next;
		}
	}
	if(flag==0){
		cout<<"输入IBSN错误或名称错误！"<<endl;
	}
	return OK;
}

//管理员对书籍进行出库操作 
Status manage_delete(List &L)
{
	int flag=0;
	char ch[20];
	List p,q,r;
	p=L->next;
	r=L;
	int n;
	cout<<"请选择1.IBSN||2.书籍名称"<<endl;
	cin>>n;
	if(n==1){
		cout<<"请输入IBSN：";
		cin>>ch;
		while(p){		//指针循环方式查找 
			if(strcmp(p->data.ibsn,ch)==0){
				q=p;
				p=p->next;
				r->next=p;
				delete q;	//释放要出库书籍结点 
				flag=1;
				cout<<"出库成功！"<<endl;
				break;
			}
			p=p->next;
			r=r->next;
		}
	}else if(n==2){
		cout<<"请输入书籍名称：";
		cin>>ch;
		while(p){		//指针循环方式查找 
			if(strcmp(p->data.name,ch)==0){
				q=p;
				p=p->next;
				r->next=p;
				delete q;	//释放要出库书籍结点 
				flag=1;
				cout<<"出库成功！"<<endl;
				break;
			}
			p=p->next;
			r=r->next;
		}
	}
	if(flag==0){
		cout<<"输入IBSN错误或名称错误！"<<endl;
	}
	return OK;
}
 

//用户更新文件
//当用户执行完所有操作后对后台文件进行更新 
Status file_output_user(List &L_1,SqList &S)
{
	strcpy(head_password,S.data[user_address].m);
	fstream file;
	file.open(file_name,ios::out);		//文件只写 
	List p;
	p=L_1->next;
	if(p==NULL){
		file<<head_password;
	}else{
		file<<head_password<<endl;
	}
	while(p){
		if(p->next==NULL){
			file<<p->data.ibsn<<"\t\t"<<p->data.name<<"\t\t"<<p->data.time;
			break;
		}
		file<<p->data.ibsn<<"\t\t"<<p->data.name<<"\t\t"<<p->data.time<<endl;
		p=p->next;
	}
	file.close();
	return 0;
}

//管理员后台文件更新
//管理员执行完所有操作后对后台文件进行更新操作 
Status file_output_manage(List L)
{
	fstream file;
	file.open("data.txt",ios::out);		//文件只写 
	List p;
	p=L->next;
	while(p){
		if(p->next==NULL){
			file<<p->data.ibsn<<"\t\t"<<p->data.name<<"\t\t"<<p->data.place<<"\t\t"<<p->data.resever<<"\t\t"<<p->data.now<<"\t\t"<<p->data.time;
			break;
		}
		file<<p->data.ibsn<<"\t\t"<<p->data.name<<"\t\t"<<p->data.place<<"\t\t"<<p->data.resever<<"\t\t"<<p->data.now<<"\t\t"<<p->data.time<<endl;
		p=p->next;
	}
	file.close();
	return 0;
}

//更新用户信息
Status file_output_user_message(SqList &S)
{
	int i=0;
	fstream file;
	file.open("user.txt",ios::out);		//文件只写 
	for(i=0;i<S.num;i++){
		if(i==S.num-1){
			file<<S.data[i].n<<"\t"<<S.data[i].m;
			break;
		}
		file<<S.data[i].n<<"\t"<<S.data[i].m<<endl;
	}
	return OK;
}

