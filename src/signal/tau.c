   
   /**
    * \file     tau.c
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
    
    #include <signal/tau.h>// 引入时延统计管理模块头文件

    // 创建并初始化全零的时延统计对象（核心构造函数）
    taus_obj * taus_construct_zero(
        const unsigned int nPoints, // 空间点数量（声源候选位置数）
        const unsigned int nPairs   // 麦克风对数量（全局配置的麦克风对数）
    ) {

        taus_obj * obj;
        // 分配主结构体内存（管理时延统计元数据）
        obj = (taus_obj *) malloc(sizeof(taus_obj));

         // 初始化元数据
        obj->nPoints = nPoints;
        obj->nPairs = nPairs;
        
        // 分配并清零时延均值数组（扁平化存储：nPoints×nPairs）
        obj->mu = (float *) malloc(sizeof(float) * nPoints * nPairs);
        memset(obj->mu, 0x00, sizeof(float) * nPoints * nPairs);
        // 分配并清零时延方差数组（扁平化存储：nPoints×nPairs）
        obj->sigma2 = (float *) malloc(sizeof(float) * nPoints * nPairs);
        memset(obj->sigma2, 0x00, sizeof(float) * nPoints * nPairs);

        return obj;

    }
    // 销毁时延统计对象（严格内存释放顺序）
    void taus_destroy(taus_obj * obj) {

        free((void *) obj->mu);
        free((void *) obj->sigma2);

        free((void *) obj);

    }
    // 格式化打印时延统计数据（调试用，按空间点分行输出）
    void taus_printf(const taus_obj * obj) {

        unsigned int iPoint;
        unsigned int iPair;

        for (iPoint = 0; iPoint < obj->nPoints; iPoint++) {

            printf("(%04u): ",iPoint);

            for (iPair = 0; iPair < obj->nPairs; iPair++) {

                printf("%03.3f (%03.3f) ",obj->mu[iPoint * obj->nPairs + iPair],obj->sigma2[iPoint * obj->nPairs + iPair]);

            }

            printf("\n");

        }

    }
