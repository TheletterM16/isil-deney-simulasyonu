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












int main(){
char ad[50];
char sicilno[20];
int secim;
int deneysayisi = 0;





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
        printf("Bellek ayrilamadi!\n");
        return 1;
    }
    
    
    
    switch(secim){
        
        case 1:
            break;
        case 2:
            break;
        case 3:
            break;
        case 4:
            break;
        case 5:
            break;
        case 6:
            break;
        case 7:
            break;
        case 8:
            break;
        case 9:
            break;
    }



    free(sonuclar);
        deneysayisi++;
} 

printf("Yapilan deney sayisi: %d\n", deneysayisi);
}














