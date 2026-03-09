  
   /**
    * \file     hop.c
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
    
    #include <signal/hop.h>// 引入跳跃处理模块头文件

    // 创建并初始化全零的跳跃数据容器（核心构造函数）
    hops_obj * hops_construct_zero(const unsigned int nSignals, const unsigned int hopSize) {

        hops_obj * obj;
        unsigned int iSignal;

        // 分配主结构体内存（管理跳跃数据元数据）
        obj = (hops_obj *) malloc(sizeof(hops_obj));

        // 初始化元数据
        obj->nSignals = nSignals;
        obj->hopSize = hopSize;
        // 分配二维数组存储空间（每个通道独立分配内存）
        obj->array = (float **) malloc(sizeof(float *) * nSignals);
        // 为每个通道分配内存并清零初始化
        for (iSignal = 0; iSignal < nSignals; iSignal++) {
            obj->array[iSignal] = (float *) malloc(sizeof(float) * hopSize);
            memset(obj->array[iSignal], 0x00, hopSize * sizeof(float));
        }

        return obj;

    }

    // 深拷贝跳跃数据容器（用于状态保存或多线程安全操作）
    hops_obj * hops_clone(const hops_obj * obj) {

        hops_obj * clone;
        unsigned int iSignal;

         // 分配新结构体内存并复制元数据
        clone = (hops_obj *) malloc(sizeof(hops_obj));

        
        clone->nSignals = obj->nSignals;
        clone->hopSize = obj->hopSize;

        // 分配并逐通道拷贝数据
        clone->array = (float **) malloc(sizeof(float *) * obj->nSignals);
        for (iSignal = 0; iSignal < obj->nSignals; iSignal++) {
            clone->array[iSignal] = (float *) malloc(sizeof(float) * obj->hopSize);
            memcpy(clone->array[iSignal], obj->array[iSignal], obj->hopSize * sizeof(float));
        }

        return clone;

    }

    // 将源跳跃数据复制到目标容器（内存需预先分配）
    void hops_copy(hops_obj * dest, const hops_obj * src) {

        unsigned int iSignal;

        for (iSignal = 0; iSignal < src->nSignals; iSignal++) {
            memcpy(dest->array[iSignal], src->array[iSignal], src->hopSize * sizeof(float));
        }

    }

    // 重置所有通道的跳跃数据为零（用于算法初始化或复位）
    void hops_zero(hops_obj * obj) {

        unsigned int iSignal;

        for (iSignal = 0; iSignal < obj->nSignals; iSignal++) {
            memset(obj->array[iSignal], 0x00, obj->hopSize * sizeof(float));
        }        

    }
    
    // 销毁跳跃数据容器（严格逆序释放内存）
    void hops_destroy(hops_obj * obj) {

        unsigned int iSignal;

        for (iSignal = 0; iSignal < obj->nSignals; iSignal++) {
            free((void *) obj->array[iSignal]);    
        }
        free((void *) obj->array);
        
        free((void *) obj);

    }

    // 格式化打印跳跃数据（调试用，按通道和采样点输出）
    void hops_printf(const hops_obj * obj) {

        unsigned int iSignal;
        unsigned int iSample;

        // 遍历所有通道和采样点
        for (iSignal = 0; iSignal < obj->nSignals; iSignal++) {

            printf("(%04u): ",iSignal);

            for (iSample = 0; iSample < obj->hopSize; iSample++) {

                printf("%+1.5f ",obj->array[iSignal][iSample]);

                if ((((iSample+1) % 16) == 0) && ((iSample+1)!=obj->hopSize)) {
                    printf("\n        ");
                }

            }

            printf("\n");

        }

    }
