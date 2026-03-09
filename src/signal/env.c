
   /**
    * \file     env.c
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
    
    #include <signal/env.h>  // 引入自定义头文件，声明结构体及接口

    // 创建并初始化全零的包络数据容器（核心构造函数）
    envs_obj * envs_construct_zero(const unsigned int nSignals, const unsigned int halfFrameSize) {
                                    // 信号通道数（如麦克风阵列的通道数）               // 半帧长度（频域数据尺寸，如FFT后保留的频点数）
        envs_obj * obj;
        unsigned int iSignal;

         // 分配主结构体内存（管理包络元数据）
        obj = (envs_obj *) malloc(sizeof(envs_obj));

         // 初始化元数据
        obj->nSignals = nSignals; // 设置信号通道数
        obj->halfFrameSize = halfFrameSize;// 设置半帧长度（频点数）
        
         // 分配二维数组存储空间（每个通道独立分配内存）
        obj->array = (float **) malloc(sizeof(float *) * nSignals);
         // 为每个通道分配内存并清零初始化
        for (iSignal = 0; iSignal < nSignals; iSignal++) {
            obj->array[iSignal] = (float *) malloc(sizeof(float) * halfFrameSize);
            memset(obj->array[iSignal], 0x00, halfFrameSize * sizeof(float));// 清零防止噪声干扰
        }

        return obj;// 返回初始化完成的包络容器

    }
    // 深拷贝包络数据容器（用于状态保存或多线程安全操作）
    envs_obj * envs_clone(const envs_obj * obj) {

        envs_obj * clone;
        unsigned int iSignal;

        clone = (envs_obj *) malloc(sizeof(envs_obj));

        clone->nSignals = obj->nSignals;
        clone->halfFrameSize = obj->halfFrameSize;

        // 分配并逐通道拷贝数据
        clone->array = (float **) malloc(sizeof(float *) * obj->nSignals);
        for (iSignal = 0; iSignal < obj->nSignals; iSignal++) {
            clone->array[iSignal] = (float *) malloc(sizeof(float) * obj->halfFrameSize);
            memcpy(clone->array[iSignal], obj->array[iSignal], obj->halfFrameSize * sizeof(float));
        }

        return clone;// 返回完全独立的副本

    }
    // 将源包络数据复制到目标容器（内存需预先分配）
    void envs_copy(envs_obj * dest, const envs_obj * src) {

        unsigned int iSignal;
        // 逐通道清零（比循环赋值更高效）
        for (iSignal = 0; iSignal < src->nSignals; iSignal++) {
            memcpy(dest->array[iSignal], src->array[iSignal], src->halfFrameSize * sizeof(float));
        }

    }
    // 重置所有通道的包络数据为零（用于算法初始化或复位）
    void envs_zero(envs_obj * obj) {

        unsigned int iSignal;

        for (iSignal = 0; iSignal < obj->nSignals; iSignal++) {
            memset(obj->array[iSignal], 0x00, obj->halfFrameSize * sizeof(float));
        }

    }
    // 销毁包络数据容器（严格逆序释放内存）
    void envs_destroy(envs_obj * obj) {

        unsigned int iSignal;

        for (iSignal = 0; iSignal < obj->nSignals; iSignal++) {
            free((void *) obj->array[iSignal]);
        }
        free((void *) obj->array);

        free((void *) obj);

    }
    // 格式化打印包络数据（调试用，按通道和采样点输出）
    void envs_printf(const envs_obj * obj) {

        unsigned int iSignal;
        unsigned int iSample;

        for (iSignal = 0; iSignal < obj->nSignals; iSignal++) {

            printf("(%04u): ",iSignal);

            for (iSample = 0; iSample < obj->halfFrameSize; iSample++) {

                printf("%+1.5f ",
                       obj->array[iSignal][iSample]);

                if ((((iSample+1) % 16) == 0) && ((iSample+1)!=obj->halfFrameSize)) {
                    printf("\n        ");
                }

            }

            printf("\n");

        }        

    }
