   
   /**
    * \file     pitch.c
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
    
    #include <signal/pitch.h>// 销毁音高信号容器（严格内存释放顺序）

    // 创建并初始化全零的音高信号容器（核心构造函数）
    pitches_obj * pitches_construct_zero(const unsigned int nSignals) {// 待处理的音高信号数量（如多通道音频信号数）

        pitches_obj * obj;

        // 分配主结构体内存（管理音高信号元数据）
        obj = (pitches_obj *) malloc(sizeof(pitches_obj));

         // 初始化元数据
        obj->nSignals = nSignals;// 设置音高信号总数
        obj->array = (float *) malloc(sizeof(float) * nSignals);// 分配一维浮点数组存储音高值（每个元素对应一个信号的音高值）
        memset(obj->array, 0x00, sizeof(float) * nSignals);// 清零初始化（默认所有音高值为0，表示未检测到有效音高）

        return obj;

    }

    // 销毁音高信号容器（严格内存释放顺序）
    void pitches_destroy(pitches_obj * obj) {

        free((void *) obj->array);
        free((void *) obj);

    }

    // 深拷贝音高信号数据（用于状态备份或多线程操作）
    void pitches_copy(pitches_obj * dest, const pitches_obj * src) {

        // 内存级复制提升效率（时间复杂度O(n)）
        memcpy(dest->array, src->array, sizeof(float) * src->nSignals);

    }

    // 重置所有音高信号值为零（快速清零操作）
    void pitches_zero(pitches_obj * obj) {

        memset(obj->array, 0x00, sizeof(float) * obj->nSignals);

    }

    // 格式化打印音高信号值（调试用，按索引分行输出）
    void pitches_printf(const pitches_obj * obj) {

        unsigned int iSignal;

        for (iSignal = 0; iSignal < obj->nSignals; iSignal++) {

            printf("(%02u): %1.5f\n",iSignal,obj->array[iSignal]);

        }

    }
