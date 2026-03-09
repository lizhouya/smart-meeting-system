
   /**
    * \file     demixing.c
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

    #include <signal/demixing.h>// 引入盲源分离模块头文件
    // 创建并初始化全零的盲源分离矩阵容器（核心数据结构）
    demixings_obj * demixings_construct_zero(const unsigned int halfFrameSize, const unsigned int nSeps, const unsigned int nChannels) {
                                            // 半帧长度（FFT频点数，如256点）     // 分离的声源数量（如同时分离3个声源）    // 麦克风通道数（如4通道阵列）
        demixings_obj * obj;
        unsigned int iSep;

        // 分配主结构体内存（管理分离矩阵元数据）
        obj = (demixings_obj *) malloc(sizeof(demixings_obj));
        
        // 初始化元数据
        obj->nSeps = nSeps;// 设置声源分离数
        obj->nChannels = nChannels;// 设置麦克风通道数
        obj->halfFrameSize = halfFrameSize;// 设置频域半帧长度（频点数）

         // 分配二维数组存储空间（每个声源对应一个频域分离矩阵）
        obj->array = (float **) malloc(sizeof(float *) * obj->nSeps);
        
        // 为每个声源的分离矩阵分配内存并清零
        for (iSep = 0; iSep < obj->nSeps; iSep++) {
            // 每个声源的矩阵维度：halfFrameSize * nChannels * 2（复数存储：实部+虚部）
            obj->array[iSep] = (float *) malloc(sizeof(float) * obj->halfFrameSize * obj->nChannels * 2);
            memset(obj->array[iSep], 0x00, sizeof(float) * obj->halfFrameSize * obj->nChannels * 2);

        }

        return obj;// 返回初始化完成的分离矩阵容器

    }
    // 销毁盲源分离矩阵容器（严格内存释放顺序）
    void demixings_destroy(demixings_obj * obj) {

        unsigned int iSep;

        for (iSep = 0; iSep < obj->nSeps; iSep++) {

            free((void *) obj->array[iSep]);

        }

        free((void *) obj->array); // 释放二维数组指针
        free((void *) obj);// 释放主结构体

    }
    // 深拷贝分离矩阵数据（用于算法迭代或状态保存）
    void demixings_copy(demixings_obj * dest, const demixings_obj * src) {

        unsigned int iSep;
        // 逐声源拷贝数据（确保内存独立）
        for (iSep = 0; iSep < src->nSeps; iSep++) {
            memcpy(dest->array[iSep], src->array[iSep], src->halfFrameSize * src->nChannels * 2 * sizeof(float));
        }  

    }
    // 重置分离矩阵为零状态（用于算法初始化或复位）
    void demixings_zero(demixings_obj * obj) {

        unsigned int iSep;

        for (iSep = 0; iSep < obj->nSeps; iSep++) {
            memset(obj->array[iSep], 0x00, obj->halfFrameSize * obj->nChannels * 2 * sizeof(float));
        }

    }
    // 格式化打印分离矩阵（调试用，展示复数形式数据）
    void demixings_printf(const demixings_obj * obj) {

        unsigned int iBin;
        unsigned int iSep;
        unsigned int iChannel;

        float real;
        float imag;
        // 遍历所有声源、频点和通道
        for (iSep = 0; iSep < obj->nSeps; iSep++) {

            printf("\nSource index: %u\n",iSep);

            for (iBin = 0; iBin < obj->halfFrameSize; iBin++) {

                printf("(%03u): ",iBin);

                for (iChannel = 0; iChannel < obj->nChannels; iChannel++) {
                    // 计算实部和虚部在数组中的位置
                    real = obj->array[iSep][iBin * obj->nChannels * 2 + iChannel * 2 + 0];
                    imag = obj->array[iSep][iBin * obj->nChannels * 2 + iChannel * 2 + 1];

                    printf("(%+1.2f + %1.2fi) ", real, imag); // 复数格式输出

                }

                printf("\n");

            }

        }

    }
