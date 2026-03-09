   
   /**
    * \file     index.c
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
    
    #include <signal/index.h>// 引入索引管理模块头文件

    // 创建并初始化全零的层级索引容器（核心构造函数）
    indexes_obj * indexes_construct_zero(const unsigned int nCoarses, const unsigned int nFines) {
                                            // 粗粒度索引数量（如空间方位角分区数）         // 每个粗粒度索引下的细粒度最大容量（如每个方位角的俯仰角细分数量）
        indexes_obj * obj;

          // 分配主结构体内存（管理索引元数据）
        obj = (indexes_obj *) malloc(sizeof(indexes_obj));

          // 初始化元数据
        obj->nCoarses = nCoarses;// 设置粗粒度索引数
        obj->nFines = nFines;// 设置每个粗粒度的细粒度容量
        obj->array = (unsigned int *) malloc(sizeof(unsigned int) * nCoarses * nFines);// 分配一维数组模拟二维索引表（nCoarses × nFines）
        memset(obj->array, 0x00, sizeof(unsigned int) * nCoarses * nFines);// 清零初始化
        obj->count = (unsigned int *) malloc(sizeof(unsigned int) * nCoarses);// 分配粗粒度索引计数器数组（记录每个粗粒度下的实际细粒度数量）
        memset(obj->count, 0x00, sizeof(unsigned int) * nCoarses); // 清零初始化


        return obj;

    }

    // 销毁索引容器（严格内存释放顺序）
    void indexes_destroy(indexes_obj * obj) {

        free((void *) obj->array);
        free((void *) obj->count);
        free((void *) obj);

    }

    // 格式化打印索引表（调试用，按粗粒度层级输出）
    void indexes_printf(const indexes_obj * obj) {

        unsigned int iCoarse;
        unsigned int iFine;

        for (iCoarse = 0; iCoarse < obj->nCoarses; iCoarse++) {

            printf("(%04u): ",iCoarse);

            if (obj->count[iCoarse] > 0) {

                for (iFine = 0; iFine < obj->count[iCoarse]; iFine++) {

                    printf("%04u ",obj->array[iCoarse * obj->nFines + iFine]);

                }

            }
            else {

                printf("-");// 无有效索引时输出占位符

            }

            printf("\n");// 结束当前粗粒度的输出行

        }

    }
