
   /**
    * \file     gain.c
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
    
    #include <signal/gain.h>// 引入增益处理模块头文件

    // 创建并初始化全零的增益矩阵容器（核心构造函数）
    gains_obj * gains_construct_zero(const unsigned int nSeps, const unsigned int nChannels) {

        gains_obj * obj;

        // 分配主结构体内存（管理增益矩阵元数据）
        obj = (gains_obj *) malloc(sizeof(gains_obj));

        // 初始化元数据
        obj->nSeps = nSeps;
        obj->nChannels = nChannels;
        
        // 分配一维数组存储空间（模拟二维矩阵：nSeps × nChannels）
        obj->array = (float *) malloc(sizeof(float) * nSeps * nChannels);
        memset(obj->array, 0x00, sizeof(float) * nSeps * nChannels);

        return obj;

    }

    // 销毁增益矩阵容器（严格内存释放顺序）
    void gains_destroy(gains_obj * obj) {

        free((void *) obj->array);
        free((void *) obj);

    }

    // 格式化打印增益矩阵（调试用，按声源和通道输出）
    void gains_printf(const gains_obj * obj) {

        unsigned int iSep;
        unsigned int iChannel;

        for (iSep = 0; iSep < obj->nSeps; iSep++) {

            printf("(%02u): ",iSep);

            for (iChannel = 0; iChannel < obj->nChannels; iChannel++) {

                printf("%+1.3f ",obj->array[iSep * obj->nChannels + iChannel]);

            }

            printf("\n");

        }

    }
