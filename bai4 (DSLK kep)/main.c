#include<stdio.h>
#include<stdlib.h>
#include<string.h>


typedef struct    {
    	char hoten[30];
    	int masv;
    	float d1, d2, d3;
}Data;
typedef struct tagNode{
    	Data infor;
    	struct tagNode *next, *prev;
}Node;
typedef struct    {
    	Node *pHead;  
    	Node *pTail;
    	int spt;
}DList;
/////////////////////////////////////
void initList(DList *L) //<- empty list
    {
    	L->pHead = NULL;
    	L->pTail = NULL;
    	L->spt = 0;
    }
/////////////////////////////////////
int emptyList(DList L) //this one checks the empty one
 {
    	return (L.spt == 0); 
}
/////////////////////////////////////
Node *searchNode(DList L, int masv){
	Node *pp = L.pHead;
	while(pp !=NULL && (pp->infor.masv != masv)){
		pp = pp->next;
	}
	return pp;
}
void insert_Head(DList *L, Data x) //Chen thong tin vao nut dau danh sach
    {
    	Node *pp; //Tao nut pp de chua X
    	pp = (Node*) malloc(sizeof(Node));
    	pp->infor = x;
    	pp->next = NULL;
		pp->prev = NULL;
    	if(emptyList(*L)){ //Danh sach rong -> pHead = pTail = pp
    			L->pHead = pp;
    			L->pTail = pp;
    		}  	
        else {
			L->pHead->prev = pp; //Ket noi truoc sau
    		pp->next = L->pHead;
    		L->pHead = pp;
    		}
    	L->spt++;
    }
void insert_Tail(DList *L, Data x)//Giong nhu tren, nhung vao nut cuoi danh sach.
    {
    	Node *pp;
    	pp = (Node*) malloc(sizeof(Node));
    	pp->infor = x;
    	pp->next = NULL;
		pp->prev = NULL;
    	if(emptyList(*L)){
    			L->pHead = pp;
    			L->pTail = pp;
    		}  	
        else {
    		L->pTail->next = pp; //node cuoi cu phai tro den node moi
			pp->prev = L->pTail;
    		L->pTail = pp;
    		}
    	L->spt++;
    }
void insert_After(DList *L, Node *q,Data x){ //Chen thong tin vao sau mot phan tu/nut (node) nao do
	Node *pp;
	if(q==NULL){
		return;
	}
	else{
		pp = (Node*) malloc(sizeof(Node));
		pp->infor = x;
		pp->next = q->next;
		q->next->prev = pp;
		q->next = pp;
		pp->prev = q;
		if(q==L->pTail){
			L->pTail = pp;
		}
		L->spt++;
	}
}
void chen_tang(DList *L, Data x){
	Node *pp = L->pHead, *q;
	while(pp!=NULL && pp->infor.masv < x.masv){
		q = pp;
		pp = pp->next;
	}
	if(pp == L->pHead){
		insert_Head(L,x);
	}
	else{
		insert_After(L,q,x);
	}
}
void tach(DList L, DList *L1, DList *L2){
	initList(L1);
	initList(L2);
	Node *pp = L.pHead;
	while(pp != NULL){
		if((pp->infor.d1+pp->infor.d2+pp->infor.d3)/3 >= 6){
			insert_Head(L1, pp->infor);
		}
		else{
			insert_Head(L2, pp->infor);
		}
		pp = pp->next;
	}
}
void ghep(DList L1, DList L2, DList *L){
	initList(L);
	Node *p1 = L1.pHead;
	Node *p2 = L2.pHead;
	if(L1.spt < L2.spt){
		while (p1!=NULL){
			insert_Head(L, p1-> infor);
			insert_Head(L, p2-> infor);
			p1 = p1 ->next;
			p2 = p2 ->next;
		}
		while (p2!=NULL){
			insert_Head(L, p2->infor);
			p2 = p2->next;
		}
	}
	else{
		while (p2!=NULL){
			insert_Head(L, p2-> infor);
			insert_Head(L, p1-> infor);
			p2 = p2 ->next;
			p1 = p1 ->next;
		}
		while (p1!=NULL){
			insert_Head(L, p1->infor);
			p1 = p1->next;
		}
	}
}
void del_Head(DList *L){
	Node *pp;
	if(emptyList(*L)){
		return;
	}
	else{
		pp = L->pHead;
		L->pHead = pp->next;
		if(L->pHead!=NULL){
			L->pHead->prev = NULL;
		}
		free(pp);
		L->spt--;
		if(L->pHead==NULL){
			L->pTail = NULL;
		}
	}
}
void del_After(DList *L, Node *q){
	Node *pp;
	if(q == NULL){
		return;
	}
	else{
		pp = q->next; //pp la phan tu can xoa
		q->next = pp->next;
		if(pp->next!=NULL){
			pp->next->prev = q;
		}
		free(pp);
		L->spt--;
		if(L->pTail==NULL || pp==L->pTail){
			L->pTail = q;
		}
	}
}
void del_masv(DList *L, int masv){
	Node *pp = L->pHead, *q;
	while(pp!=NULL && (pp->infor.masv!=masv)){
		q = pp;
		pp = pp->next;
	}
	if(pp == NULL){
		return;
	}
	else{
		if(pp ==L->pHead){
			del_Head(L);
		}
		else{
			del_After(L,q);
		}
	}
}
Node* timkiemtheoten(DList L, char x[30]){
	for(Node *i = L.pHead; i!=NULL; i=i->next){
		if(strcmp(i->infor.hoten,x)== 0){
			return i;
		}
	}
	return NULL;
}

///////////////////////////////////////
void nhap(Data *x){
    printf("\nNhap ma sv: ");
    scanf("%d", &(x->masv));
    if(x->masv > 0){
        printf("Nhap ten sv: ");
        scanf("%s", (x->hoten));
        printf("Nhap diem mon 1: ");
        scanf("%f", &(x->d1));
        printf("Nhap diem mon 2: ");
        scanf("%f", &(x->d2));
        printf("Nhap diem mon 3: ");
        scanf("%f", &(x->d3));
    }
}
void in(Data x){
    printf("Ten: %s, Ma: %d, Diem 1: %.2f, Diem 2: %.2f, Diem 3: %.2f\n", 
            x.hoten, x.masv, x.d1, x.d2, x.d3);
}
void processList(DList L){
    Node *pp = L.pHead;
    while( pp != NULL ){
        	in(pp->infor); //in dữ liệu trong node 
        	pp = pp->next;
    	}
}
void processList_prev(DList L){
    Node *pp = L.pTail;
    while( pp != NULL ){
        	in(pp->infor); //in dữ liệu trong node 
        	pp = pp->prev;
    	}
}
/////////////////////////////////////////

int main(){
    DList L;
	int kt = 0;
	Data x;
	initList(&L); //tao ra 1 ds rong
	do{
	    printf("\nChuong trinh lam viec voi DSLK don SV\n");
		printf("____________________________________________\n");
	    printf("\n1: Them nut vao dau danh sach");
	    printf("\n2: Them nut vao cuoi danh sach");
	    printf("\n3: Them nut vao sau mot nut khac trong danh sach");
		printf("\n4: Them nut theo thu tu tang dan");
		printf("\n5: Tach ds cho cac sinh vien co diem tb > 6");
		printf("\n6: Gop lai cac danh sach");
		printf("\n7: Xoa nut o dau danh sach");
		printf("\n8: Xoa nut o sau mot nut khac");
		printf("\n9: Xoa theo ma sv");
		printf("\n10: Tim thong tin sinh vien theo ten");
		printf("\n11: Duyet ds next");
		printf("\n12: Duyet ds prev");
	    printf("\n0: Thoat");
	    printf("\nMoi ban chon: ");
		printf("____________________________________________\n");
	    int chon;
	    scanf("%d", &chon);
	    switch(chon){
	        case 1: 
	            printf("Nhap thong tin sv can them: ");
	            nhap(&x);
	            if(x.masv > 0) 
                	insert_Head(&L, x);
            	break;
            case 2:	
	            printf("Nhap thong tin sv can them: ");
	            nhap(&x);
	            if(x.masv > 0) 
                	insert_Tail(&L, x);
            	break;
            case 3:
	            printf("Nhap thong tin sv can them: ");
	            nhap(&x);
	            if(x.masv > 0){
					Node *c;
					int masv;
					printf("Nhap ma sv muon chen sau: ");
					scanf("%d",&masv);
					c = searchNode(L, masv);
					if(c!=NULL){
                		insert_After(&L,c,x);
					}
				}
				break;
			case 4:
	            printf("Nhap thong tin sv can them: ");
	            nhap(&x);
	            if(x.masv > 0) 
                	chen_tang(&L, x);
            	break;
			case 5:
				DList L1;
				DList L2;
				tach(L,&L1,&L2);
					printf("Tach thanh cong\n");
				break;
			case 6:
				DList l;
				ghep(L1,L2,&l);
				L = l;
				printf("Gop thanh cong\n");
				break;
			case 7:
				del_Head(&L);
				printf("Xoa Thanh Cong\n");
				break;
			case 8:
				printf("Nhap ma sv truoc sv can xoa: ");
				int masv;
				scanf("%d",&masv);
				if(masv > 0){
					Node *c;
					c = searchNode(L,masv);
					del_After(&L,c);
					printf("Xoa ok\n");
				}
				break;
			case 9:
				printf("Nhap ma sv truoc sv can xoa: ");
				int masv1;
				scanf("%d",&masv1);
				if(masv1 > 0){
					del_masv(&L,masv1);
				}
				break;
			case 10:
				char name[30];
				printf("\nNhap ten sinh vien can tim: \n");
				scanf("%s",name);
				Node *vt = timkiemtheoten(L, name);
				if(vt==NULL){
					printf("Khong tim thay sinh vien\n");
				}
				else{
					in(vt->infor);
				}
				break;
            case 11: 
                processList(L);
                break;
			case 12: 
                processList_prev(L);
                break;      
            case 0: 
                printf("It's high noon\n");
	            kt = 1;
				break;
			default:
				printf("Du lieu nhap ko phu hop v:");
				break;
        }
	}while(kt==0); 
}
