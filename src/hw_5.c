#include <stdio.h>

int main(void){
    int in_voice, out_voice, city_voice;
    int in_message, out_message;
    scanf("%d %d %d %d %d", &in_voice,&out_voice, &city_voice,&in_message, &out_message);

    // 月租費
    int monthly_fee[] = {183, 383, 983};

    // 免費通話時間額度 (秒)
    int free_in_voice[]   = {500, 600, 700};
    int free_out_voice[]  = {400, 500, 600};
    int free_city_voice[] = {300, 400, 500};

    // 免費簡訊額度 (則)
    int free_in_msg[]  = {10, 20, 30};
    int free_out_msg[] = {15, 25, 35};

    // 語音費率 (元/秒)
    double rate_in_voice[]   = {0.08,   0.07,   0.06};
    double rate_out_voice[]  = {0.1393, 0.1304, 0.1087};
    double rate_city_voice[] = {0.1349, 0.1217, 0.1018};

    // 簡訊費率 (元/則)
    double rate_in_msg[]  = {1.1287, 1.1127, 0.9572};
    double rate_out_msg[] = {1.4803, 1.2458, 1.1243};
    
    double cost;
    double pay;
    double min_cost;
    int best_plan;

    for (int i = 0 ; i < 3; i++){
        

        cost = (in_voice - free_in_voice[i] > 0 ? in_voice - free_in_voice[i] : 0) * rate_in_voice[i] +
               (out_voice - free_out_voice[i] > 0 ? out_voice - free_out_voice[i] : 0) * rate_out_voice[i] +
               (city_voice - free_city_voice[i] > 0 ? city_voice - free_city_voice[i] : 0) * rate_city_voice[i] +
               (in_message - free_in_msg[i] > 0 ? in_message - free_in_msg[i] : 0) * rate_in_msg[i] +
               (out_message - free_out_msg[i] > 0 ? out_message - free_out_msg[i] : 0) * rate_out_msg[i];
        pay = (cost > monthly_fee[i]) ? cost : monthly_fee[i];
        if( i == 0)
        {
            min_cost = pay;
            best_plan = monthly_fee[0];
        }
            
        else
            if(min_cost > pay)
            {
                min_cost = pay;
                best_plan = monthly_fee[i];
            }
    }
    printf("%d\n%d\n", (int)min_cost, best_plan);

    return 0;
}
