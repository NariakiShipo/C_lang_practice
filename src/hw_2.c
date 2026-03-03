#include <stdio.h>

int main(){
    int player[3] = {0,0,0};
    int sum = 0;
    int base[3] = {0,0,0};
    for(int i = 0 ; i < 3;i++){
        scanf("%d", &player[i]);
        getchar();
        if(player[i] >= 4)
            player[i] = 0;
        if(i > 0){
            for(int j = 0; j < i ; j++)
                if(player[j] > 0)
                {
                    int new_pos = player[j] + player[i];
                    if(new_pos >= 4){
                        player[j] = 0;
                    }
                    else
                        player[j] = (player[j] + player[i])%4;
                }       
        }
    }
    
    int score = sum / 4;
    for(int i = 0 ; i < 3;i++){
        switch (player[i]) {
            case 1:
                base[0] = 1;
            break;
            case 2:
                base[1] = 1;
            break;
            case 3:
                base[2] = 1;
            break;
            default:
            break;
        } 
    }
    printf("%d\n", score);
    for(int i = 0 ; i < 2;i++){
        printf("%d ",base[i]);
    }
    printf("%d",base[2]);
    // printf("%d %d %d",base_1, base_2 ,base_3);
    return 0;
}

// AI Suggest
/*
#include <stdio.h>

int main(void) {
	int hit[3];
	int base1 = 0, base2 = 0, base3 = 0;
	int score = 0;

	for (int i = 0; i < 3; i++) {
		if (scanf("%d", &hit[i]) != 1) {
			return 0;
		}
	}

	for (int i = 0; i < 3; i++) {
		int k = hit[i];

		if (k == 0) {
			continue;
		}

		if (k == 4) {
			score += base1 + base2 + base3 + 1;
			base1 = base2 = base3 = 0;
			continue;
		}

		if (k == 3) {
			score += base1 + base2 + base3;
			base1 = 0;
			base2 = 0;
			base3 = 1;
		} else if (k == 2) {
			score += base2 + base3;
			base3 = base1;
			base2 = 1;
			base1 = 0;
		} else if (k == 1) {
			score += base3;
			base3 = base2;
			base2 = base1;
			base1 = 1;
		}
	}

	printf("%d\n", score);
	printf("%d %d %d\n", base1, base2, base3);

	return 0;
}

*/