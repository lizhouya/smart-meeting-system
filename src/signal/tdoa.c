   
   /**
    * \file     tdoa.c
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
    
    #include <signal/tdoa.h>// 引入时延差管理模块头文件

    // 创建并初始化全零的时延差对象（核心构造函数）
    tdoas_obj * tdoas_construct_zero(
        const unsigned int nPoints, // 空间点数量（声源候选位置数）
        const unsigned int nPairs // 麦克风对数量（全局配置的麦克风对数）
    ) {

        tdoas_obj * obj;

        // 分配主结构体内存（管理时延差元数据）
        obj = (tdoas_obj *) malloc(sizeof(tdoas_obj));

        // 初始化元数据
        obj->nPoints = nPoints;
        obj->nPairs = nPairs;

        // 分配并清零时延差数组（存储每个空间点-麦克风对的时延差，单位：采样点数
        obj->array = (unsigned int *) malloc(sizeof(unsigned int) * nPoints * nPairs);
        memset(obj->array, 0x00, sizeof(unsigned int) * nPoints * nPairs);

        // 分配并清零每对麦克风的最小时延差（全局统计）
        obj->min = (unsigned int *) malloc(sizeof(unsigned int) * nPairs);
        memset(obj->min, 0x00, sizeof(unsigned int) * nPairs);

        // 分配并清零每对麦克风的最大时延差（全局统计）
        obj->max = (unsigned int *) malloc(sizeof(unsigned int) * nPairs);
        memset(obj->max, 0x00, sizeof(unsigned int) * nPairs);

        return obj;

    }

    // 销毁时延差对象（严格内存释放顺序）
    void tdoas_destroy(tdoas_obj * obj) {

        free((void *) obj->array);
        free((void *) obj->min);
        free((void *) obj->max);
        free((void *) obj);

    }

    // 格式化打印时延差数据（调试用，分区块输出）
    void tdoas_printf(const tdoas_obj * obj) {

        unsigned int iPoint;
        unsigned int iPair;

        // 遍历所有空间点，输出各麦克风对的时延差
        for (iPoint = 0; iPoint < obj->nPoints; iPoint++) {

            printf("(%04u): ",iPoint);

            for (iPair = 0; iPair < obj->nPairs; iPair++) {

                printf("%04u ",obj->array[iPoint * obj->nPairs + iPair]);

            }

            printf("\n");

        }

        // 输出每对麦克风的全局最小/最大时延差
        printf("(min): ");

        for (iPair = 0; iPair < obj->nPairs; iPair++) {

            printf("%04u ",obj->min[iPair]);

        }

        printf("\n");

        printf("(max): ");

        for (iPair = 0; iPair < obj->nPairs; iPair++) {

            printf("%04u ",obj->max[iPair]);

        }

        printf("\n");

    }
