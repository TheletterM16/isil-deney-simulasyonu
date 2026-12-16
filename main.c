#include <stdio.h>
#include <stdlib.h>

const double c_su = 4186.0;

void enBuyukEnKucuk(const double *sonuclar, int n, int *maxindis, int *minindis)
{
   *maxindis = 0; *minindis = 0; int i;

   for (i=1;i<n;i++){
    if (*(sonuclar + i) > *(sonuclar + *maxindis)){
        *maxindis = i;
    }
    if (*(sonuclar + i) < *(sonuclar + *minindis)){
        *minindis = i;
}
}
}

void isiMiktari(const double *ozgulisi, const double *m, const double *dT, double *sonuclar)
{
    int i;
    for (i = 0; i < 8; i++) {
        *(sonuclar + i) = (*m) * (*(ozgulisi + i)) * (*dT);
    }
}

void sicaklikdegisimi(const double *ozgulisi, const double *Q, const double *m, double *sonuclar)
{
    int i;
    for (i = 0; i < 8; i++) {
        *(sonuclar + i) = (*Q) / ((*m) * (*(ozgulisi + i)));
    }
}

void kutleolcum(const double *ozkutle,double *V,const double *m,double *sonuclar){

int i;
    for (i=0; i<8;i++){
        *(sonuclar+i) = (*(ozkutle + i)) * (*V);
    }

}

void isisigasi(const double *ozkutle, const double *ozgulisi, const double *V, double *sonuclar)
{
    int i;
    double kutle;
    for (i = 0; i < 8; i++) {
        kutle = (*(ozkutle + i)) * (*V);             
        *(sonuclar + i) = kutle * (*(ozgulisi + i)); 
    }
}

void boyuzamahesap(const double *L0,const double *boycauzama, const double *dT,double *sonuclar)
{  int i;

    for (i=0;i<8;i++){
    *(sonuclar+i)= (*(L0)) * (*(boycauzama+i)) * (*(dT)) * 1000  ;
}
}

void hacimcegenlesme(const double *V, const double *boycauzama, const double *dT ,double *sonuclar)
{
int i;
    for (i = 0; i < 8; i++) {
        *(sonuclar + i) = (*V) * (3 * (*(boycauzama + i))) * (*dT) * 1000000;
    }
}

void isiiletimi(const double *iletkenlik,const double *A,const double *d,const double *T1,const double *T2,double *sonuclar)
{
int i;
    for (i = 0; i < 8; i++) {
        *(sonuclar + i) = (*(iletkenlik + i)) * (*A) * ((*T1) - (*T2)) / (*d);
    }
}

void isiticisuresi(const double *dT,const double *ozgulisi,const double *P,const double *m,double *sonuclar){

int i;
for (i=0;i<8;i++){
    *(sonuclar+i) = (*m) * (*(ozgulisi+i)) *(*(dT)) / (*(P));
}

}

void isildenge(const double *T1,const double *T2,const double *m1,const double *m2,const double *ozgulisi,const double *c_su,double *sonuclar){

    int i;
    for(i=0;i<8;i++){
        *(sonuclar+i) = ((*m1)*(*T1)*(*(ozgulisi+i))+(*m2)*(*T2)*(*c_su))/((*m1)*(*(ozgulisi+i))+(*m2)*(*c_su));
    }


}






void baslikvebilgi(const char *ad, const char *sicilno, int deneyno, const char *deneyadi){

    printf("-------Deney Tutanagi-------\n");
    printf("Muhendis: %s", ad);
    printf("Sicil no: %s", sicilno);
    printf("Deney %d: %s\n", deneyno,deneyadi);
}

void sonuclariyazdir(const char **malzemeler, const double *sonuclar, const char *sembol, const char *birim)
{
    int i, maxindis, minindis;
    printf("----------------------------\n");
    for (i = 0; i < 8; i++) {
        printf("%-10s : %s = %.2f %s\n", *(malzemeler + i), sembol, *(sonuclar + i), birim);
    }
    enBuyukEnKucuk(sonuclar, 8, &maxindis, &minindis);
    printf("En yuksek: %s (%.2f %s)\n", *(malzemeler + maxindis), *(sonuclar + maxindis), birim);
    printf("En dusuk : %s (%.2f %s)\n", *(malzemeler + minindis), *(sonuclar + minindis), birim);
}







int main(){
char ad[50];
char sicilno[20];
int secim,toplamsaniye;
int deneysayisi = 0;
int i, maxindis, minindis;
double m,m1,m2, dT,L0,L,P;
double Q, V,A,d,T1,T2;



const char *malzemeler[8] = {
"Aluminyum","Bakir","Demir","Gumus","Altin","Kursun","Titanyum","Cam"
};

const double ozgulisi[8] = {
    900,385,450,235,129,128,523,840
};
 
const double ozkutle[8] = {
    2700,8960,7870,10490,19300,11340,4510,2500
};

const double boycauzama[8] = {
    23e-6,17e-6,12e-6,19e-6,14e-6,29e-6,8.6e-6,9e-6
};      

const double iletkenlik[8] = {
    237,401,80,429,318,35,22,1.0
};  

printf("Adinizi giriniz: ");
fgets(ad, 50 , stdin);

printf("Sicil numaranizi giriniz: ");
fgets(sicilno, 20 ,stdin);


while (1)
{    
    
    printf("-Yapmak istediginiz deneyi seciniz-\n");
    printf("1-Isi Miktari Deneyi\n2-Sicaklik Degisimi Deneyi\n3-Kutle Olcum Deneyi\n4-Isi Sigasi Deneyi\n5-Boyca Uzama Deneyi\n6-Hacimce Genlesme Deneyi\n7-Isi Iletimi Deneyi\n8-Isitici Suresi Deneyi\n9-Isil Denge Deneyi\n0-Cikis\nSeciminiz:");
    scanf("%d",&secim);

    if (secim==0){     
        break;
    }
    if (secim>9 || secim<0){
        printf("Gecersiz secim,tekrar secim yapin!\n");
        continue;
        }
    
    double *sonuclar = (double *)malloc(8 * sizeof(double));
    if (sonuclar == NULL) {
        printf("Bellek ayrilamadi\n");
        return 1;
    }
    
    
    
    switch(secim){
        
        case 1:
            printf("Kutleyi giriniz: ");    
            scanf("%lf", &m);
            m = (m<0)?-m:m;            
            
            printf("Sicaklik degisimini giriniz: ");
            scanf("%lf", &dT);
            
            isiMiktari(ozgulisi, &m, &dT, sonuclar);
            
            baslikvebilgi(ad, sicilno, 1, "Isi Miktari");
            sonuclariyazdir(malzemeler, sonuclar, "Q", "J");
            
            if (dT < 0) { printf("Yorum: Cisim isi verdi.\n"); }
            break;
            
        case 2:
            do{
            printf("Cismin kutlesini giriniz: ");
            scanf("%lf", &m);
            m = (m<0)? -m:m;
            if (m==0){
                printf("Kutle sifir olamaz,tekrar giriniz!\n");
                continue;    
            }
        
            printf("Cisme verilen isiyi giriniz: ");
            scanf("%lf", &Q);


            sicaklikdegisimi(ozgulisi,&Q,&m, sonuclar);
            baslikvebilgi(ad,sicilno,2,"Sicaklik degisimi");
            sonuclariyazdir(malzemeler,sonuclar,"dT","C");
        } while (m==0);
            
        
        
        
        
        break;
        
        case 3:
            printf("Numunenin hacmini giriniz: ");
            scanf("%lf",&V);
            V = (V < 0) ? -V : V;  /* Hacim negatif olamaz */

            kutleolcum(ozkutle,&V,&m,sonuclar);
            baslikvebilgi(ad,sicilno,3,"Kutle Olcum Deneyi");
            sonuclariyazdir(malzemeler,sonuclar,"m","kg");
            break;
        case 4:
            printf("Numunenin hacmini giriniz: ");
            scanf("%lf",&V);
            V = (V < 0) ? -V : V;
            isisigasi(ozkutle, ozgulisi, &V, sonuclar);
            baslikvebilgi(ad, sicilno, 4, "Isi Sigasi Deneyi");
            sonuclariyazdir(malzemeler, sonuclar, "C", "J/K");
            
            break;
        case 5:
        printf ("Cubugun ilk boyunu giriniz: ");
        scanf("%lf", &L0);
        L0 = (L0 < 0) ? -L0 : L0;
        printf("Sicaklik degisimini giriniz: ");
        scanf("%lf", &dT);
        
        
        boyuzamahesap(&L0, boycauzama, &dT, sonuclar);
        baslikvebilgi(ad, sicilno, 5, "Boyca Uzama Deneyi");
        printf("-----------------------\n");


        

            
            printf("----------------------------\n");
            for (i = 0; i < 8; i++) {
                L = L0 + (*(sonuclar + i) / 1000); // son boy (metre)
             printf("%-10s : dL = %.2f mm, L = %.6f m\n", *(malzemeler + i), *(sonuclar + i), L);
        }   
            enBuyukEnKucuk(sonuclar, 8, &maxindis, &minindis);
            printf("En yuksek: %s (%.2f mm)\n", *(malzemeler + maxindis), *(sonuclar + maxindis));
            printf("En dusuk : %s (%.2f mm)\n", *(malzemeler + minindis), *(sonuclar + minindis));

        







            break;
        case 6:

        printf("Cismin ilk hacmini giriniz: ");
        scanf("%lf", &V);
        V = (V<0)?-V:V;
        printf("Sicaklik degisimini giriniz: ");
        scanf("%lf", &dT);
        hacimcegenlesme(&V,boycauzama,&dT,sonuclar);
        baslikvebilgi(ad, sicilno, 6, "Hacimce Genlesme Deneyi");
        sonuclariyazdir(malzemeler, sonuclar, "dV", "cm3");




            break;  
        case 7:
        printf("Levhanin alanini giriniz: ");
        scanf("%lf", &A);
        A = (A < 0) ? -A : A;
        sifirkurali:
        printf("Levhanin kalinligini giriniz: ");
        scanf("%lf", &d);
        d = (d < 0) ? -d : d;
        if (d == 0){
            printf("Kalinlik sifir olamaz!\n");
            goto sifirkurali;
        }
        printf("Sicak tarafin sicakligini giriniz: ");
        scanf("%lf", &T1);
        printf("Soguk tarafin sicakligini giriniz: ");
        scanf("%lf", &T2);

        isiiletimi(iletkenlik,&A,&d,&T1,&T2,sonuclar);
        baslikvebilgi(ad, sicilno, 7, "Isi iletimi Deneyi");
        sonuclariyazdir(malzemeler, sonuclar, "P", "W");

            break;
        case 8:
        printf("Cismin kutlesini giriniz: ");
        scanf("%lf", &m);
        m = (m<0)? -m : m;

        
        printf("Sicaklik artisini giriniz: ");
        scanf("%lf", &dT);
         while (dT < 0) {
                printf("Sicaklik artisi negatif olamaz, tekrar giriniz: ");
                scanf("%lf", &dT);
        }

        
        printf("Isiticinin gucunu giriniz: ");
        scanf("%lf", &P);
        P = (P<0) ? -P : P;
        while (P == 0) {
                printf("Guc sifir olamaz, tekrar giriniz: ");
                scanf("%lf", &P);
                P = (P < 0) ? -P : P;
            }
        isiticisuresi(&dT, ozgulisi, &P, &m, sonuclar);
        baslikvebilgi(ad, sicilno, 8, "Isitici Suresi Deneyi");
        printf("----------------------------\n");
        for (i =0; i < 8; i++) {
        toplamsaniye = (int)(*(sonuclar + i));
        printf("%-10s : t = %.2f s (%d dk : %02d sn)\n", *(malzemeler+i), *(sonuclar+i), toplamsaniye/60, toplamsaniye % 60);
        }
        enBuyukEnKucuk(sonuclar, 8, &maxindis, &minindis);
        printf("En yuksek: %s (%.2f s)\n", *(malzemeler + maxindis), *(sonuclar + maxindis));
        printf("En dusuk : %s (%.2f s)\n", *(malzemeler + minindis), *(sonuclar + minindis));
        break;
        case 9: 
        printf("Parcanin kutlesini giriniz: ");
        scanf("%lf", &m1);
        m1 = (m1<0)? -m1 :m1;
        printf("Parcanin sicakligini giriniz: ");
        scanf("%lf", &T1);
        printf("Suyun kutesini giriniz: ");
        scanf("%lf", &m2);
        m2 = (m2<0)? -m2 :m2;
        while(m1==0&&m2==0){
            printf("m1 ve m2 ayni anda sifir olamaz! Tekrar giriniz.\n");
            printf("Parcanin kutlesini giriniz: ");
            scanf("%lf", &m1);
            m1 = (m1 < 0) ? -m1 : m1;
            printf("Suyun kutesini giriniz: ");
            scanf("%lf", &m2);
            m2 = (m2<0)? -m2 :m2;

        }
        printf("Suyun sicakligini giriniz: ");
        scanf("%lf", &T2);

        isildenge(&T1,&T2,&m1,&m2,ozgulisi,&c_su,sonuclar);
        baslikvebilgi(ad, sicilno, 9, "Isil Denge (Kalorimetre) Deneyi");
        sonuclariyazdir(malzemeler, sonuclar, "T_son", "C");
        if (T1 > T2) {
            printf("Yorum: Malzeme isi verdi, su isi aldi.\n");
        }       
        else if (T1 < T2) {
            printf("Yorum: Su isi verdi, malzeme isi aldi.\n");
        } 
         else {
            printf("Yorum: Isi alisverisi olmadi.\n");
}

        break;
    }   



    free(sonuclar);
        deneysayisi++;
} 

printf("Yapilan deney sayisi: %d\n", deneysayisi);


    return 0;
    
}



 










