/* Project 48: Railway Waiting-List Manager. C11, no external libraries. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#define SEATS 5
#define WAIT 10
#define NAME 61

typedef struct { int id, age; char name[NAME]; } Passenger;
typedef struct { Passenger data[WAIT]; int front, rear, count; } Queue;
static Passenger seats[SEATS];
static Queue q;
static int next_id = 1001;
int is_empty(const Queue *a){return a->count==0;}
int is_full(const Queue *a){return a->count==WAIT;}
int enqueue(Queue *a, Passenger p){if(is_full(a))return 0;a->data[a->rear]=p;a->rear=(a->rear+1)%WAIT;a->count++;return 1;}
int dequeue(Queue *a, Passenger *p){if(is_empty(a))return 0;*p=a->data[a->front];a->front=(a->front+1)%WAIT;a->count--;return 1;}
int remove_waiting(Queue *a,int id){int n=a->count,found=0;Passenger p;for(int i=0;i<n;i++){dequeue(a,&p);if(p.id==id)found=1;else enqueue(a,p);}return found;}
int available(void){int n=0;for(int i=0;i<SEATS;i++)if(!seats[i].id)n++;return n;}
/* Return 0 on EOF; reject overlong input rather than silently truncating. */
int line(char *buf,size_t size){if(!fgets(buf,(int)size,stdin))return 0;size_t n=strlen(buf);if(n&&buf[n-1]=='\n')buf[n-1]='\0';else if(!feof(stdin)){int c;while((c=getchar())!='\n'&&c!=EOF){}return -1;}return 1;}
int integer(const char *prompt,int lo,int hi,int *out){char b[128],*end;for(;;){printf("%s",prompt);int k=line(b,sizeof b);if(!k)return 0;if(k>0){long x=strtol(b,&end,10);if(end!=b){while(isspace((unsigned char)*end))end++;if(!*end&&x>=lo&&x<=hi){*out=(int)x;return 1;}}}puts("Invalid input. Try again.");}}
void book(void){if(!available()&&is_full(&q)){puts("Waiting list is full. No booking created.");return;}Passenger p={0};char b[128];for(;;){printf("Passenger name: ");int k=line(b,sizeof b);if(!k)return;if(k>0){char *s=b;while(isspace((unsigned char)*s))s++;size_t n=strlen(s);while(n&&isspace((unsigned char)s[n-1]))s[--n]=0;if(n>0&&n<NAME){strcpy(p.name,s);break;}}puts("Name must contain 1 to 60 characters.");}if(!integer("Age: ",1,120,&p.age))return;p.id=next_id++;for(int i=0;i<SEATS;i++)if(!seats[i].id){seats[i]=p;printf("R%d confirmed in S1-%d.\n",p.id,i+1);return;}enqueue(&q,p);printf("R%d added to waiting list at WL %d.\n",p.id,q.count);}
void cancel(void){int id;if(!integer("Booking ID number (e.g. 1001): ",1001,2147483647,&id))return;for(int i=0;i<SEATS;i++)if(seats[i].id==id){seats[i]=(Passenger){0};printf("R%d cancelled.\n",id);if(dequeue(&q,&seats[i]))printf("R%d (%s) promoted to S1-%d.\n",seats[i].id,seats[i].name,i+1);else printf("Seat S1-%d is now available.\n",i+1);return;}if(remove_waiting(&q,id))printf("R%d cancelled from waiting list.\n",id);else puts("Booking ID not found.");}
void confirmed(void){if(available()==SEATS){puts("No confirmed passengers.");return;}puts("Seat   ID       Name (age)");for(int i=0;i<SEATS;i++)if(seats[i].id)printf("S1-%d   R%d   %s (%d)\n",i+1,seats[i].id,seats[i].name,seats[i].age);}
void waiting(void){if(is_empty(&q)){puts("Waiting list is empty.");return;}for(int i=0;i<q.count;i++){Passenger p=q.data[(q.front+i)%WAIT];printf("WL %d: R%d %s (%d)\n",i+1,p.id,p.name,p.age);}printf("front=%d rear(next)=%d count=%d\n",q.front,q.rear,q.count);}
void search(void){int id;if(!integer("Booking ID number (e.g. 1001): ",1001,2147483647,&id))return;for(int i=0;i<SEATS;i++)if(seats[i].id==id){printf("R%d %s (%d) Confirmed S1-%d\n",id,seats[i].name,seats[i].age,i+1);return;}for(int i=0;i<q.count;i++){Passenger p=q.data[(q.front+i)%WAIT];if(p.id==id){printf("R%d %s (%d) Waiting WL %d\n",id,p.name,p.age,i+1);return;}}puts("Booking ID not found.");}
int main(void){int c;for(;;){puts("\n=== RAILWAY WAITING-LIST MANAGER ===\n1. Book ticket\n2. Cancel ticket\n3. Display confirmed\n4. Display waiting list\n5. Search booking\n6. Check available seats\n7. Exit");if(!integer("Choice: ",1,7,&c))break;switch(c){case 1:book();break;case 2:cancel();break;case 3:confirmed();break;case 4:waiting();break;case 5:search();break;case 6:printf("Available seats: %d/%d; Waiting: %d/%d\n",available(),SEATS,q.count,WAIT);break;case 7:puts("Goodbye.");return 0;}}return 0;}
