// ========================================
// 【仕様（v1.0 最短完成版）】
// ・要素：4つ（0〜3）／重複：なし
// ・最大試行回数：8回（4 Hitで即勝利）
// ・入力チェック：最小限（まずは正常系を通して完成優先）
// ・拡張機能：なし（履歴表示・CPU・保存は後回し）
// ========================================

#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#define N 4
#define TRIALNUM 8

int main(void){
    
    int semianswer[N + 1] = {0, 1, 2, 3, 4};
    srand((unsigned int)time(NULL));
    for(int i = 0; i < N; i++){
        int j = i + rand() % ((N + 1) - i);
        int tmp = semianswer[i];
        semianswer[i] = semianswer[j];
        semianswer[j] = tmp;
    }

    int answer[N];
    for(int i = 0; i < N; i++){
        answer[i] = semianswer[i];
    }

    printf("=====ヒットアンドブロー=====\n");
    int winflag = 0;

    int question[N] = {0, 0, 0, 0};
    int trycount = 0;

    while(trycount < TRIALNUM){

        printf("【TRY: %d】\n", trycount + 1);
        
        for(int j = 0; j < N; j++){
            printf("(%d回目）数値を4回入力してください（0～4のみ有効）-->", j + 1);
            scanf("%d", &question[j]);
            if(question[j] < 0 || question[j] > 4){
                printf("エラー：数値は0～4の値のいずれかを入力してください。\n");
                j--;
                continue;
            }
        }
        
        int overrapflag = 0;
        for(int j = 0; j < N; j++){
            for(int k = j + 1; k < N; k++){
                if(question[j] == question[k]){
                    overrapflag++;
                }
            }
        }
        if(overrapflag > 0){
            printf("エラー：同じ数値は入力不可です。\n");
            printf("\n");
            continue;
        }
        
        int hit = 0;
        int blow = 0;
        for(int j = 0; j < N; j++){
            if(answer[j] == question[j]){
                hit++;
            }
            for(int k = 0; k < N; k++){
                if(j != k && answer[j] == question[k]){
                    blow++;
                }
            }
        }
        
        if(hit == 4){
            winflag = 1;
            break;
        } else{
            printf("不正解。数値のみ正解：%d/%d個。数値の場所の両方正解：%d/%d個\n", blow, N, hit, N);
            printf("\n");
        }

        trycount++;
    }

    if(winflag == 1){
        printf("正解！%d回目で正解できました。\n", trycount + 1);
    } else{
        printf("挑戦失敗です。残り挑戦回数が0になりました。\n");
        printf("答え：");
        for(int i = 0; i < N; i++){
            printf("%d", answer[i]);
        }
    }
}