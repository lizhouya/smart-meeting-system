
   /**
    * \file     freq.c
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
    
    #include <signal/freq.h>// 引入频率处理模块头文件
    
    // 创建并初始化全零的频域数据容器（核心构造函数）
    freqs_obj * freqs_construct_zero(const unsigned int nSignals, const unsigned int halfFrameSize) {

        freqs_obj * obj;
        unsigned int iSignal;

        // 分配主结构体内存（管理频域数据元数据）
        obj = (freqs_obj *) malloc(sizeof(freqs_obj));

         // 初始化元数据
        obj->nSignals = nSignals;
        obj->halfFrameSize = halfFrameSize;
        
         // 分配二维数组存储空间（每个通道独立分配内存）
        obj->array = (float **) malloc(sizeof(float *) * nSignals);
        // 为每个通道分配内存并清零初始化
        for (iSignal = 0; iSignal < nSignals; iSignal++) {
            // 每个通道的频域数据以复数形式存储（实部 + 虚部）
            obj->array[iSignal] = (float *) malloc(sizeof(float) * halfFrameSize * 2);
            memset(obj->array[iSignal], 0x00, halfFrameSize * 2 * sizeof(float));// 清零防止噪声干扰
        }

        return obj; // 返回初始化完成的频域容器

    }
    // 深拷贝频域数据容器（用于状态保存或多线程安全操作）
    freqs_obj * freqs_clone(const freqs_obj * obj) {

        freqs_obj * clone;
        unsigned int iSignal;

        clone = (freqs_obj *) malloc(sizeof(freqs_obj));

        clone->nSignals = obj->nSignals;
        clone->halfFrameSize = obj->halfFrameSize;

        clone->array = (float **) malloc(sizeof(float *) * obj->nSignals);
        for (iSignal = 0; iSignal < obj->nSignals; iSignal++) {
            clone->array[iSignal] = (float *) malloc(sizeof(float) * obj->halfFrameSize * 2);
            memcpy(clone->array[iSignal], obj->array[iSignal], obj->halfFrameSize * 2 * sizeof(float));
        }

        return clone;

    }
    // 将源频域数据复制到目标容器（内存需预先分配）
    void freqs_copy(freqs_obj * dest, const freqs_obj * src) {

        unsigned int iSignal;

        for (iSignal = 0; iSignal < src->nSignals; iSignal++) {
            memcpy(dest->array[iSignal], src->array[iSignal], src->halfFrameSize * 2 * sizeof(float));
        }

    }
    // 重置所有通道的频域数据为零（用于算法初始化或复位）

    void freqs_zero(freqs_obj * obj) {

        unsigned int iSignal;

        for (iSignal = 0; iSignal < obj->nSignals; iSignal++) {
            memset(obj->array[iSignal], 0x00, obj->halfFrameSize * 2 * sizeof(float));
        }

    }
    // 销毁频域数据容器（严格逆序释放内存）
    void freqs_destroy(freqs_obj * obj) {

        unsigned int iSignal;

        for (iSignal = 0; iSignal < obj->nSignals; iSignal++) {
            free((void *) obj->array[iSignal]);
        }
    	free((void *) obj->array);

    	free((void *) obj);

    }
    // 格式化打印频域数据（调试用，按通道和采样点输出）
    void freqs_printf(const freqs_obj * obj) {

        unsigned int iSignal;
        unsigned int iSample;

        for (iSignal = 0; iSignal < obj->nSignals; iSignal++) {

            printf("(%04u): ",iSignal);

            for (iSample = 0; iSample < obj->halfFrameSize; iSample++) {

                printf("(%+1.5f + %+1.5fj) ",
                       obj->array[iSignal][iSample*2 + 0],
                       obj->array[iSignal][iSample*2 + 1]);

                if ((((iSample+1) % 8) == 0) && ((iSample+1)!=obj->halfFrameSize)) {
                    printf("\n        ");
                }

            }

            printf("\n");

        }        

    }
