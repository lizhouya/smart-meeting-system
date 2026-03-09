   
   /**
    * \file     track.c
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
    
    #include <signal/track.h>// 引入轨迹管理模块头文件

    // 构造函数：创建并初始化全零的轨迹对象
    tracks_obj * tracks_construct_zero(const unsigned int nTracks) {

        tracks_obj * obj;
        unsigned int iTrack;

         // 分配主结构体内存
        obj = (tracks_obj *) malloc(sizeof(tracks_obj));

         // 初始化元数据
        obj->nTracks = nTracks;// 设置轨迹总数
         // 分配并清零轨迹坐标数组（三维坐标：x/y/z或极坐标）
        obj->array = (float *) malloc(sizeof(float) * 3 * nTracks);
        memset(obj->array, 0x00, sizeof(float) * 3 * nTracks);

          // 分配并清零轨迹唯一标识符数组
        obj->ids = (unsigned long long *) malloc(sizeof(unsigned long long) * nTracks);
        memset(obj->ids, 0x00, sizeof(unsigned long long) * nTracks);

         // 分配标签字符串指针数组
        obj->tags = (char **) malloc(sizeof(char *) * nTracks);

            // 初始化每个标签为256字节空字符串
        for (iTrack = 0; iTrack < nTracks; iTrack++) {

            obj->tags[iTrack] = (char *) malloc(sizeof(char) * 256);
            strcpy(obj->tags[iTrack], "");// 安全初始化空字符串

        }

        // 分配并清零轨迹活动度数组（置信度或活跃度）
        obj->activity = (float *) malloc(sizeof(float) * nTracks);
        memset(obj->activity, 0x00, sizeof(float) * nTracks);

        return obj;

    }

    // 析构函数：销毁轨迹对象并释放内存
    void tracks_destroy(tracks_obj * obj) {

        unsigned int iTrack;

        free((void *) obj->array);
        free((void *) obj->ids);

        for (iTrack = 0; iTrack < obj->nTracks; iTrack++) {
            free((void *) obj->tags[iTrack]);
        }
        free((void *) obj->tags);

        free((void *) obj->activity);
        free((void *) obj);

    }

    // 克隆函数：深拷贝轨迹对象（完全独立副本）
    tracks_obj * tracks_clone(const tracks_obj * obj) {

        tracks_obj * clone;
        unsigned int iTrack;

        clone = (tracks_obj *) malloc(sizeof(tracks_obj));

        clone->nTracks = obj->nTracks;

          // 深拷贝坐标数组
        clone->array = (float *) malloc(sizeof(float) * 3 * obj->nTracks);
        memcpy(clone->array, obj->array, sizeof(float) * 3 * obj->nTracks);

          // 深拷贝ID数组
        clone->ids = (unsigned long long *) malloc(sizeof(unsigned long long) * obj->nTracks);
        memcpy(clone->ids, obj->ids, sizeof(unsigned long long) * obj->nTracks);

         // 分配并深拷贝标签字符串
        clone->tags = (char **) malloc(sizeof(char *) * obj->nTracks);

        for (iTrack = 0; iTrack < obj->nTracks; iTrack++) {

            clone->tags[iTrack] = (char *) malloc(sizeof(char) * 256);
            strcpy(clone->tags[iTrack], "");
            
        }

           // 深拷贝活动度数组
        clone->activity = (float *) malloc(sizeof(float) * obj->nTracks);
        memcpy(clone->activity, obj->activity, sizeof(float) * obj->nTracks);

        return clone;

    }

    // 复制函数：将源对象数据覆盖到目标对象
    void tracks_copy(tracks_obj * dest, const tracks_obj * src) {

        unsigned int iTrack;

        dest->nTracks = src->nTracks;
         // 拷贝坐标和ID数组
        memcpy(dest->array, src->array, sizeof(float) * 3 * src->nTracks);
        memcpy(dest->ids, src->ids, sizeof(unsigned long long) * src->nTracks);
        
        // 拷贝标签字符串（覆盖原有内容）
        for (iTrack = 0; iTrack < src->nTracks; iTrack++) {

            strcpy(dest->tags[iTrack], src->tags[iTrack]);

        }

        // 拷贝活动度数组
        memcpy(dest->activity, src->activity, sizeof(float) * src->nTracks);

    }

    // 清零函数：重置所有数据为初始状态
    void tracks_zero(tracks_obj * obj) {

        unsigned int iTrack;

        memset(obj->array, 0x00, sizeof(float) * 3 * obj->nTracks);
        memset(obj->ids, 0x00, sizeof(unsigned long long) * obj->nTracks);       

        // 重置标签为空字符串
        for (iTrack = 0; iTrack < obj->nTracks; iTrack++) {
            
            strcpy(obj->tags[iTrack], "");

        }

        memset(obj->activity, 0x00, sizeof(float) * obj->nTracks);

    }

    // 调试函数：格式化打印所有轨迹信息
    void tracks_printf(const tracks_obj * obj) {

        unsigned int iTrack;

        for (iTrack = 0; iTrack < obj->nTracks; iTrack++) {

            printf("(%04llu)-[%s]: %+1.3f %+1.3f %+1.3f - %1.3f\n",
                   obj->ids[iTrack],
                   obj->tags[iTrack],
                   obj->array[iTrack * 3 + 0],
                   obj->array[iTrack * 3 + 1],
                   obj->array[iTrack * 3 + 2],
                   obj->activity[iTrack]);
            
        }

    }
