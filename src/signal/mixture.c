   
   /**
    * \file     mixture.c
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
    
    #include <signal/mixture.h>// 引入混合概率模型头文件

    // 创建并初始化全零的混合概率管理对象（核心构造函数）
    mixture_obj * mixture_construct_zero(const unsigned int nPots, const unsigned int nTracks) {
                                        // 潜在声源数量（候选目标数）                   // 已跟踪声源数量（确认目标数）
        mixture_obj * obj;

        // 分配主结构体内存（管理混合概率元数据）
        obj = (mixture_obj *) malloc(sizeof(mixture_obj));

        // 生成声源-跟踪的分配组合（例如：候选目标与已跟踪目标的关联假设）
        obj->assignations = combining_generate(nPots, nTracks);

        // 初始化元数据
        obj->nPots = nPots;// 潜在声源数量
        obj->nTracks = nTracks;// 已跟踪声源数量
        obj->nTracksNewFalse = nTracks + 2;// 扩展跟踪数（考虑新目标/虚警）
        obj->nCombinations = obj->assignations->nAssignations;// 总组合数
       
        // 分配并初始化各类概率存储数组
        // AICD条件概率：存在性(A)/独立性(I)/检测(D)/关联(C)的概率模型
        obj->p_Ez_AICD = (float *) malloc(sizeof(float) * (3+nTracks) * obj->nPots );
        memset(obj->p_Ez_AICD, 0x00, sizeof(float) * (3+nTracks) * obj->nPots );

        // 扩展跟踪的联合概率（含虚警和新目标）
        obj->p_Eszs_phics = (float *) malloc(sizeof(float) * obj->nTracksNewFalse * obj->nPots);
        memset(obj->p_Eszs_phics, 0x00, sizeof(float) * obj->nTracksNewFalse * obj->nPots);

          // 扩展跟踪的先验概率
        obj->p_phics = (float *) malloc(sizeof(float) * obj->nTracksNewFalse * obj->nPots);        
        memset(obj->p_phics, 0x00, sizeof(float) * obj->nTracksNewFalse * obj->nPots);

        // 组合相关概率（似然/先验/后验）
        obj->p_Ez_phic = (float *) malloc(sizeof(float) * obj->nCombinations);
        memset(obj->p_Ez_phic, 0x00, sizeof(float) * obj->nCombinations);

        obj->p_phic = (float *) malloc(sizeof(float) * obj->nCombinations);
        memset(obj->p_phic, 0x00, sizeof(float) * obj->nCombinations);

        obj->p_phic_Ez = (float *) malloc(sizeof(float) * obj->nCombinations);
        memset(obj->p_phic_Ez, 0x00, sizeof(float) * obj->nCombinations);

        return obj;

    }

    // 销毁混合概率对象（严格内存释放顺序）
    void mixture_destroy(mixture_obj * obj) {

        assignations_destroy(obj->assignations);// 释放分配组合资源

         // 依次释放所有概率数组
        free((void *) obj->p_Ez_AICD);// 释放AICD条件概率内存
        free((void *) obj->p_Eszs_phics);// 释放扩展联合概率内存
        free((void *) obj->p_phics);// 释放扩展先验概率内存
        free((void *) obj->p_Ez_phic);// 释放组合似然概率内存
        free((void *) obj->p_phic);// 释放组合先验概率内存
        free((void *) obj->p_phic_Ez);// 释放组合后验概率内存

        free((void *) obj);// 释放主结构体内存

    }

    // 格式化打印混合概率数据（调试用）
    void mixture_printf(const mixture_obj * obj) {

        unsigned int iTrack;
        unsigned int iTrackNewFalse;
        unsigned int iPot;
        unsigned int iCombination;

        // 打印AICD模型条件概率
        printf("p(E|A) = ");// 存在性概率
        for (iPot = 0; iPot < obj->nPots; iPot++) {
            printf("%+1.3e ",obj->p_Ez_AICD[0 * obj->nPots + iPot]);
        }
        printf("\n");

        printf("p(E|I) = ");// 独立性概率
        for (iPot = 0; iPot < obj->nPots; iPot++) {
            printf("%+1.3e ",obj->p_Ez_AICD[1 * obj->nPots + iPot]);
        }
        printf("\n");

        printf("p(z|D) = ");// 检测概率
        for (iPot = 0; iPot < obj->nPots; iPot++) {
            printf("%+1.3e ",obj->p_Ez_AICD[2 * obj->nPots + iPot]);
        }
        printf("\n");

        // 打印各跟踪的关联概率
        for (iTrack = 0; iTrack < obj->nTracks; iTrack++) {
            printf("p(z|C,%u) = ",iTrack);// 第iTrack个跟踪的关联概率
            for (iPot = 0; iPot < obj->nPots; iPot++) {
                printf("%+1.3e ", obj->p_Ez_AICD[3 * obj->nPots + iPot]);
            }
            printf("\n");
        }
        printf("\n");

        // 打印扩展跟踪的联合概率（含虚警/新目标）
        printf("p(E,z|phi(s)):\n");
        for (iTrackNewFalse = 0; iTrackNewFalse < obj->nTracksNewFalse; iTrackNewFalse++) {
            
            printf("  phi = %d: ",iTrackNewFalse-2);// phi=-2:虚警, -1:新目标, ≥0:既有跟踪
            for (iPot = 0; iPot < obj->nPots; iPot++) {
                printf("%+1.3e ",obj->p_Eszs_phics[iTrackNewFalse * obj->nPots + iPot]);
            }
            printf("\n");

        }
        printf("\n");

         // 打印扩展跟踪的先验概率
        printf("p(phi(s)):\n");
        for (iTrackNewFalse = 0; iTrackNewFalse < obj->nTracksNewFalse; iTrackNewFalse++) {
            
            printf("  phi = %d: ",iTrackNewFalse-2);
            for (iPot = 0; iPot < obj->nPots; iPot++) {
                printf("%+1.3e ",obj->p_phics[iTrackNewFalse * obj->nPots + iPot]);
            }
            printf("\n");

        }
        printf("\n");

        // 打印组合概率（似然/先验/后验）
        printf("p(E,z|phi), p(phi), p(phi|E,z):\n");

        for (iCombination = 0; iCombination < obj->nCombinations; iCombination++) {

            printf("  ");

            // 打印当前组合的分配状态（例如：0 1 -1 表示目标0关联，目标1关联，新目标）
            for (iPot = 0; iPot < obj->nPots; iPot++) {

                printf("%+01d ",obj->assignations->array[iCombination * obj->nPots + iPot]);

            }

            // 打印该组合的似然、先验、后验概率
            printf(": %+1.3e %+1.3e %+1.3e\n",obj->p_Ez_phic[iCombination],obj->p_phic[iCombination],obj->p_phic_Ez[iCombination]);

        }       

    }
