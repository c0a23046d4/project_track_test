#include <stdio.h>
//入力される駅と距離を構造体に格納
typedef struct journey{
    int start;//出発駅
    int end;//到着駅
    float length;//距離
} journey;

journey count[100];//入力された出発駅、到着駅、距離を格納する入れる
float max_length = 0; //最長距離の格納
int a = 0; //路線の数
int max_stations = 0; //最大駅数
int path[100]; //通った駅
int max_path[100]; // 最長経路を保存
int max_path_len = 0;//最長経路の長さ（駅数-1）

//再帰処理で行う
void keiro_keisan(int start, int visitied[], float all_lenghth, int path_count){
    int flag = 0;
    for(int i=0; i<a; i++){
        //今いる駅から出発する路線で、まだ行ったことがない駅へ進める場合
        if(count[i].start == start && !visitied[count[i].end]){
            //おとずれた駅にフラグを立てる
            visitied[count[i].end] = 1;
            //おとずれた駅を配列に代入（これでどの順に駅に訪れたか分かる
            path[path_count+1] = count[i].end;
            keiro_keisan(count[i].end, visitied, all_lenghth+count[i].length, path_count+1);
            visitied[count[i].end] = 0;
            flag = 1;
        }
    }

    //進むことが出来ない時の処理
    if(!flag){
        if(all_lenghth > max_length){
            max_length = all_lenghth;
            max_path_len = path_count;
            for(int i=0; i<=path_count; i++){
                max_path[i] = path[i];
            }
        }
    }
}

int main(void) {
    int x, y; //構造体に格納させるための変数
    float z;

    // 入力を1行ずつ読み取る
    while (1) {
        int result = scanf("%d , %d , %f", &x, &y, &z);

        //どのように入力を終わらせればいいかわからないので三つちゃんと入力
        //できなかった（もう入力することがない）場合終わるようにする
        if (result != 3) {
            break;
        }

        // 構造体に格納
        count[a].start  = x;
        count[a].end    = y;
        count[a].length = z;
        a++;
    }   

    //最大駅数をmax_stationsに代入
    for(int i=0; i<a; i++){
        if(count[i].start > max_stations){
            max_stations = count[i].start;
        }
        if(count[i].end > max_stations){
            max_stations = count[i].end;
        }
    }

    //全駅をスタート駅として探索
    for(int start=1; start<=max_stations; start++){
        int visitied[100] = {0};//すべての駅を０（まだ通っていない状態）にする
        visitied[start] = 1; //１駅目を１（通った状態）にする
        path[0] = start; //初めの１駅目を入れる
        keiro_keisan(start, visitied, 0, 0); //keiro_keisan(初めの駅、今まで通った駅の記録、今までの総距離、今の通った駅の数)
    }


    //結果を出力
    for(int i=0; i<=max_path_len; i++){
        printf("%d\n", max_path[i]);
    }


    return 0;
}

