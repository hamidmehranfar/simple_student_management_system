#include <stdio.h>
#include <string.h>

struct student{
	long int ID;
	char fname[100];
	char lname[100];
};
struct lesson{
	long int ID;
	char lesson_n[100];
	int mark;
	int unit; 
};

void start(void);
void student(void);
void lesson(void);
void average(long int ID);
void save(void);
void load(void);
void load_les(long int ID);
void show(void);
void show_les(long int ID);
int check(long int ID);
int count(void);
int check_les(long int ID);
int main(void){
	int ans=0;
	start();
	long int ID;
	while(ans!=7){
		printf("*******************\n\n");
		printf("Menu :\n\n");
		printf("1-Enter Info Student\n");
		printf("2-Enter Info Lesson\n");
		printf("3-See Average\n");
		printf("4-Save Your Info\n");
		printf("5-Load Your Info\n");
		printf("6-Show Info\n");
		printf("7-Exit\n\n");
		printf("Enter Your Choice :  ");
		scanf("%d",&ans);
		if(ans==1){
			printf("\n*******************\n\n");
			student();
		}
		else if(ans==2){
			lesson();
		}
		else if(ans==3){
			printf("\nPlease Enter Your Student ID :  ");
			scanf("%ld",&ID);
			average(ID);
		}
		else if(ans==4){
			save();
			FILE *clean_stu;
			clean_stu=fopen("temp1_stu.txt","w");
			FILE *clean_les;
			clean_les=fopen("temp1_les.txt","w");
			fclose(clean_stu);
			fclose(clean_les);
		}
		else if(ans==5){
			load();
		}
		else if(ans==6){
			show();
		}
		else if(ans==7){
			printf("\nGoodbye . Have A Good Time !!");
		}
	}
}
void start(void){
	FILE *start1;
	FILE *start2;
	FILE *temp1;
	FILE *temp2;
	start1=fopen("temp_stu.txt","w");
	start2=fopen("temp_les.txt","w");
	temp1=fopen("temp1_stu.txt","w");
	temp2=fopen("temp1_les.txt","w");
	fclose(start1);
	fclose(start2);
}
void student(void){
	struct student student1;
	int temp;
	FILE *add;
	add=fopen("temp_stu.txt","a");
	FILE *add1;
	add1=fopen("temp1_stu.txt","a");
	printf("Please Enter Student ID :  ");
	scanf("%ld",&student1.ID);
	temp=check(student1.ID);
	while(temp==-1){
		printf("This ID Has Used . Choose Another One :  ");
		scanf("%ld",&student1.ID);
		temp=check(student1.ID);
	}
	fflush(stdin);
	printf("Please Enter Your Name :  ");
	fgets(student1.fname,100,stdin);
	printf("Please Enter Your Family :  ");
	fgets(student1.lname,100,stdin);
	fprintf(add,"%ld\n%s%s", student1.ID , student1.fname , student1.lname);
	fprintf(add1,"%ld\n%s%s", student1.ID , student1.fname , student1.lname);
	printf("Your Information added succesfully. \n\n");
	fclose(add);
	fclose(add1);
}
void lesson(void){
	struct lesson lesson1;
	int temp;
	char hold='y';
	FILE *add;
	add=fopen("temp_les.txt","a");
	FILE *add1;
	add1=fopen("temp1_les.txt","a");
	long int user;
	char hold1[50];
	printf("Please Enter Student ID :  ");
	scanf("%ld",&lesson1.ID);
	int temp1=check_les(lesson1.ID);
	while(hold=='y'){
		if(temp1==0){
			fflush(stdin);
			printf("Please Enter Your Lesson Name :  ");
			fgets(lesson1.lesson_n,100,stdin);
			temp=strlen(lesson1.lesson_n);
			lesson1.lesson_n[temp-1]='\0';
			printf("Please Enter Your Lesson Unit :  ");
			scanf("%d",&lesson1.unit);
			printf("Please Enter Your Lesson Mark :  ");
			scanf("%d",&lesson1.mark);
			fflush(stdin);
			fprintf(add,"%ld %s %d %d\n",lesson1.ID,lesson1.lesson_n,lesson1.unit,lesson1.mark);
			fprintf(add1,"%ld %s %d %d\n",lesson1.ID,lesson1.lesson_n,lesson1.unit,lesson1.mark);
			printf("Do You Want To Add Another Lesson : (y or n)  ");
			scanf("%c",&hold);
		}
		else {
			printf("There Is No Person With This ID .\n\n");
			fclose(add);
			fclose(add1);
			return;
		}
	}
	printf("Your Information Added Succesfully. \n\n");
	fclose(add);
	fclose(add1);
}
void average(long int ID){
	struct lesson lesson1;
	FILE *check;
	FILE *check_l;
	check=fopen("temp_les.txt","r");
	check_l=fopen("lesson.txt","r");
	double sum=0,ave=0,ans;
	char temp[100];
	fscanf(check,"%ld %s %d %d",&lesson1.ID,lesson1.lesson_n,&lesson1.unit,&lesson1.mark);
	while(fgets(temp,100,check)!=NULL){
		if(lesson1.ID==ID){
			ave+=lesson1.mark*lesson1.unit;
			sum+=lesson1.unit;
		}
		fscanf(check,"%ld %s %d %d",&lesson1.ID,lesson1.lesson_n,&lesson1.unit,&lesson1.mark);
	}
	fscanf(check_l,"%ld %s %d %d",&lesson1.ID,lesson1.lesson_n,&lesson1.unit,&lesson1.mark);
	if(sum==0){
		while(fgets(temp,100,check_l)!=NULL){
			if(lesson1.ID==ID){
				ave+=lesson1.mark*lesson1.unit;
				sum+=lesson1.unit;
			}
			fscanf(check_l,"%ld %s %d %d",&lesson1.ID,lesson1.lesson_n,&lesson1.unit,&lesson1.mark);
		}
	}
	if(sum!=0){
		ans=ave/sum;
		printf("\nAverage is %lf\n\n",ans);
	}
	else{
		printf("Avarage is 0!!\n\n");
	}
	fclose(check);
	fclose(check_l);
}
void save(void){
	struct student student1;
	struct lesson lesson1;
	FILE *stu_list;
	stu_list=fopen("temp1_stu.txt","r");
	FILE *les_list;
	les_list=fopen("temp1_les.txt","r");
	FILE *student;
	student=fopen("student.txt","a");
	FILE *lesson;
	lesson=fopen("lesson.txt","a");
	char temp[200];
	fscanf(stu_list,"%ld",&student1.ID);
	while(fgets(temp,200,stu_list)!=NULL){
		fgets(student1.fname,100,stu_list);
		fgets(student1.lname,100,stu_list);
		fprintf(student,"%ld\n%s%s",student1.ID,student1.fname,student1.lname);
		fscanf(stu_list,"%ld",&student1.ID);
	}
	fclose(student);
	fclose(stu_list);
	fscanf(les_list,"%ld %s %d %d",&lesson1.ID,lesson1.lesson_n,&lesson1.unit,&lesson1.mark);
	while(fgets(temp,100,les_list)!=NULL){
		fprintf(lesson,"%ld %s %d %d\n",lesson1.ID,lesson1.lesson_n,lesson1.unit,lesson1.mark);
		fscanf(les_list,"%ld %s %d %d",&lesson1.ID,lesson1.lesson_n,&lesson1.unit,&lesson1.mark);
	}
	printf("Your Information Saved Succesfully !!\n\n");
	fclose(lesson);
	fclose(les_list);
}
void load(void){
	struct student student1;
	int temp1;
	FILE *student;
	student=fopen("student.txt","r");
	FILE *lesson;
	lesson=fopen("lesson.txt","r");
	char temp[200];
	if(student==NULL && lesson==NULL ){
		printf("There Is No Information To Show !!");
		return;
	}
	fscanf(student,"%ld",&student1.ID);
	while(fgets(temp,200,student)!=NULL){
		fgets(student1.fname,200,student);
		temp1=strlen(student1.fname)-1;
		student1.fname[temp1]=' ';
		fgets(student1.lname,200,student);
		temp1=strlen(student1.lname)-1;
		student1.lname[temp1]='\0';
		strcat(student1.fname,student1.lname);
		printf("\t|----------------------------------------------------------|\n");
		printf("\t| Student ID : %-18dName : %-19s|\n",student1.ID,student1.fname);
		printf("\t|--------------------------------|------------|------------|\n");
		printf("\t| Lesson Name                    |    Unit    |    Mark    |\n");
		printf("\t|--------------------------------|------------|------------|\n");
		load_les(student1.ID);
		fscanf(student,"%ld",&student1.ID);
	}
	fclose(student);
	fclose(lesson);
}
void load_les(long int ID){
	struct lesson lesson1;
	float unit=0,mark=0;
	FILE *lesson;
	lesson=fopen("lesson.txt","r");
	char temp[200];
	int hold;
	hold=count();
	for(int i=0;i<hold;i++){
		fscanf(lesson,"%ld %s %d %d",&lesson1.ID,lesson1.lesson_n,&lesson1.unit,&lesson1.mark);
		if(lesson1.ID==ID){
			printf("\t| %-31s|      %-6d|      %-6d|\n",lesson1.lesson_n,lesson1.unit,lesson1.mark);
			printf("\t|--------------------------------|------------|------------|\n");
			unit+=lesson1.unit;
			mark+=(lesson1.mark*lesson1.unit);
		}
	}
	if(unit==0){
		printf("\t| Average = 0                                              |\n");
	}
	else {
		printf("\t| Average =  %-46f|\n",mark/unit);
	}
	printf("\t|----------------------------------------------------------|\n\n\n");
	fclose(lesson);
}
void show(void){
	struct student student1;
	int temp1;
	FILE *student;
	student=fopen("temp_stu.txt","r");
	FILE *lesson;
	lesson=fopen("temp_les.txt","r");
	char temp[200];
	fscanf(student,"%ld",&student1.ID);
	while(fgets(temp,200,student)!=NULL){
		fgets(student1.fname,200,student);
		temp1=strlen(student1.fname)-1;
		student1.fname[temp1]=' ';
		fgets(student1.lname,200,student);
		temp1=strlen(student1.lname)-1;
		student1.lname[temp1]='\0';
		strcat(student1.fname,student1.lname);
		printf("\t|----------------------------------------------------------|\n");
		printf("\t| Student ID : %-18dName : %-19s|\n",student1.ID,student1.fname);
		printf("\t|--------------------------------|------------|------------|\n");
		printf("\t| Lesson Name                    |    Unit    |    Mark    |\n");
		printf("\t|--------------------------------|------------|------------|\n");
		show_les(student1.ID);
		fscanf(student,"%ld",&student1.ID);
	}
	fclose(student);
	fclose(lesson);
}
void show_les(long int ID){
	struct lesson lesson1;
	float unit=0,mark=0;
	FILE *lesson;
	lesson=fopen("temp_les.txt","r");
	char temp[200];
	fscanf(lesson,"%ld %s %d %d",&lesson1.ID,lesson1.lesson_n,&lesson1.unit,&lesson1.mark);
	while(fgets(temp,200,lesson)!=NULL){
		if(lesson1.ID==ID){
			printf("\t| %-31s|      %-6d|      %-6d|\n",lesson1.lesson_n,lesson1.unit,lesson1.mark);
			printf("\t|--------------------------------|------------|------------|\n");
			unit+=lesson1.unit;
			mark+=(lesson1.mark*lesson1.unit);
		}
		fscanf(lesson,"%ld %s %d %d",&lesson1.ID,lesson1.lesson_n,&lesson1.unit,&lesson1.mark);
	}
	if(unit==0){
		printf("\t| Average = 0                                              |\n");
	}
	else {
		printf("\t| Average =  %-46f|\n",mark/unit);
	}
	printf("\t|----------------------------------------------------------|\n\n\n");
	fclose(lesson);
}
int check(long int ID){
	struct student student1;
	FILE  *check1;
	check1=fopen("temp_stu.txt","r");
	FILE *check2;
	check2=fopen("student.txt","r");
	char temp[200];
	fscanf(check1,"%d",&student1.ID);
	while(fgets(temp,200,check1)!=NULL){
		if(student1.ID==ID){
			fclose(check1);
			return -1;
		}
		fgets(student1.fname,200,check1);
		fgets(student1.lname,200,check1);
		fscanf(check1,"%d",&student1.ID);
	}
	if(check2!=NULL){
		fscanf(check2,"%d",&student1.ID);
		while(fgets(temp,200,check2)!=NULL){
			if(student1.ID==ID){
				fclose(check2);
				return -1;
			}
			fgets(student1.fname,200,check2);
			fgets(student1.lname,200,check2);
			fscanf(check2,"%d",&student1.ID);
		}
	}
	fclose(check1);
	fclose(check2);
	return 0;
}
int count(void){
	FILE *line;
	line=fopen("lesson.txt","r");
	char temp[200];
	int counter=0;
	while(fgets(temp,200,line)!=NULL){
		counter++;
	}
	return counter;
}
int check_les(long int ID){
	FILE  *check1;
	check1=fopen("temp_stu.txt","r");
	char temp[200];
	long int check_id;
	int count=-1;
	fscanf(check1,"%d",&check_id);
	while(fgets(temp,200,check1)!=NULL){
		if(check_id==ID){
			fclose(check1);
			count=0;
			break;
		}
		fgets(temp,200,check1);
		fgets(temp,200,check1);
		fscanf(check1,"%d",&check_id);
	}
	fclose(check1);
	return count;
}
