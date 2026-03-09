   
   /**
    * \file     postprob.c
    * \author   François Grondin <francois.grondin2@usherbrooke.ca>
    * \version  2.0
    * \date     2018-03-18
    * \copyright
    *
    * Permission is hereby granted, free of charge, to any person obtaining
    * a copy of this software and associated documentation files (the
    * "Software"), to deal in the Software without restriction, including
    * without limitation the rights to use, copy, modify, merge, publish,
    * distribute, sublicense, and/or sell copies of the Software, and to
    * permit persons to whom the Software is furnished to do so, subject to
    * the following conditions:
    *
    * The above copyright notice and this permission notice shall be
    * included in all copies or substantial portions of the Software.
    *
    * THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND,
    * EXPRESS OR IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF
    * MERCHANTABILITY, FITNESS FOR A PARTICULAR PURPOSE AND
    * NONINFRINGEMENT. IN NO EVENT SHALL THE AUTHORS OR COPYRIGHT HOLDERS BE
    * LIABLE FOR ANY CLAIM, DAMAGES OR OTHER LIABILITY, WHETHER IN AN ACTION
    * OF CONTRACT, TORT OR OTHERWISE, ARISING FROM, OUT OF OR IN CONNECTION
    * WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE SOFTWARE.
    *
    */

    #include <signal/postprob.h>// 引入后验概率计算模块头文件

    // 创建并初始化全零的后验概率对象（核心构造函数）
    postprobs_obj * postprobs_construct_zero(const unsigned int nPots, const unsigned int nTracks) {
                                                                // 潜在声源数量（候选目标数）   // 已跟踪声源数量（确认目标数）
        postprobs_obj * obj;

        // 分配主结构体内存（管理后验概率元数据）
        obj = (postprobs_obj *) malloc(sizeof(postprobs_obj));

        // 初始化元数据
        obj->nPots = nPots;// 设置潜在声源数量
        obj->nTracks = nTracks;// 设置已跟踪声源数量

        // 分配并初始化新声源后验概率数组（每个潜在声源作为新目标的概率）
        obj->arrayNew = (float *) malloc(sizeof(float) * nPots);
        memset(obj->arrayNew, 0x00, sizeof(float) * nPots);

        // 分配并初始化跟踪声源关联概率矩阵（nTracks行×nPots列）
        obj->arrayTrack = (float *) malloc(sizeof(float) * nTracks * nPots);
        memset(obj->arrayTrack, 0x00, sizeof(float) * nTracks * nPots);

        // 分配并初始化跟踪声源总概率数组（每个跟踪声源的总概率）
        obj->arrayTrackTotal = (float *) malloc(sizeof(float) * nTracks);
        memset(obj->arrayTrackTotal, 0x00, sizeof(float) * nTracks);        
        
        return obj;// 返回初始化完成的后验概率对象

    }    

    // 销毁后验概率对象（严格内存释放顺序）
    void postprobs_destroy(postprobs_obj * obj) {

        free((void *) obj->arrayNew);
        free((void *) obj->arrayTrack);
        free((void *) obj->arrayTrackTotal);
        free((void *) obj);

    }

    // 格式化打印后验概率数据（调试用）
    void postprobs_printf(const postprobs_obj * obj) {

        unsigned int iTrack;
        unsigned int iPot;

          // 打印新声源后验概率
        printf("p(new|E,z): ");

        for (iPot = 0; iPot < obj->nPots; iPot++) {
        
            printf("%+1.3e ",obj->arrayNew[iPot]);

        }

        printf("\n");

        // 遍历所有跟踪声源，打印其关联概率及总概率
        for (iTrack = 0; iTrack < obj->nTracks; iTrack++) {

            printf("  p(%u|E,z): ",iTrack);

            for (iPot = 0; iPot < obj->nPots; iPot++) {

                printf("%+1.3e ",obj->arrayTrack[iTrack * obj->nPots + iPot]);

            }

            printf("> %+1.3f\n",obj->arrayTrackTotal[iTrack]);

        }

    }
