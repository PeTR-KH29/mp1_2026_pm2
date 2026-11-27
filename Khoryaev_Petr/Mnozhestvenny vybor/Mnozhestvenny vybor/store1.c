//#include <stdio.h>
//
//int main() {
//    char n = 'f';
//    char tovar[10] = { '0', '1', '2', '3', '4', '5', '6', '7', '8', '9' };
//    double sum = 0;
//    int col_vo[10] = { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 };
//    double price[10] = { 100.0, 157.9, 123.56, 506.99, 20.01, 367.67, 865.0, 787.56, 8597.87, 99.9 };
//
//    while (n != 's') {
//        printf("VVedite kod tovara ot 0 do 9 (ili 's' dlya vyhoda):\n");
//
//        scanf_s(" %c", &n, 1);
//
//        if (n == 's') {
//            break;
//        }
//
//        int found = 0; 
//        for (int i = 0; i < 10; i++) {
//            if (tovar[i] == n) {
//                col_vo[i]++;
//                sum += price[i];
//                found = 1; 
//                break;     
//            }
//        }
//
//        if (!found) {
//            printf("neverny kod\n");
//        }
//    }
//
//    printf("\n--------- ITOG ---------\n");
//    for (int i = 0; i < 10; i++) {
//        if (col_vo[i] != 0) {
//            printf("tovar: %c |||| col-vo: %d |||| cena za 1 st: %.2lf |||| obshaya cena: %.2lf\n",
//                tovar[i], col_vo[i], price[i], price[i] * col_vo[i]);
//        }
//    }
//    printf("Obschaya summa vseh tovarov: %.2lf\n", sum);
//
//    return 0;
//}
