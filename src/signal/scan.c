   
   /**
    * \file     scan.c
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
    
    #include <signal/scan.h>// 引入多层级扫描管理模块头文件

    // 创建并初始化空的多层级扫描对象（核心构造函数）
    scans_obj * scans_construct_null(const unsigned int nLevels) {// 扫描层级数（如多分辨率处理的层级）

        scans_obj * obj;

        // 分配主结构体内存（管理多层级扫描元数据）
        obj = (scans_obj *) malloc(sizeof(scans_obj));

        // 初始化元数据
        obj->nLevels = nLevels;// 设置扫描层级数
        
        // 分配并初始化层级指针数组（每个层级包含不同处理模块的数据）
        obj->points = (points_obj **) malloc(sizeof(points_obj *) * nLevels);
        memset(obj->points, 0x00, sizeof(points_obj *) * nLevels);// 空间坐标数据

        obj->tdoas = (tdoas_obj **) malloc(sizeof(tdoas_obj *) * nLevels);
        memset(obj->tdoas, 0x00, sizeof(tdoas_obj *) * nLevels); // 时延估计数据

        obj->deltas = (deltas_obj **) malloc(sizeof(deltas_obj *) * nLevels);
        memset(obj->deltas, 0x00, sizeof(deltas_obj *) * nLevels);// 空间增量数据

        obj->spatialindexes = (spatialindexes_obj **) malloc(sizeof(spatialindexes_obj *) * nLevels);
        memset(obj->spatialindexes, 0x00, sizeof(spatialindexes_obj *) * nLevels);// 空间索引结构

        obj->pairs = (pairs_obj *) NULL;// 麦克风对配置（全局共享，非层级独立）

        obj->indexes = (indexes_obj **) malloc(sizeof(indexes_obj *) * nLevels);
        memset(obj->indexes, 0x00, sizeof(indexes_obj *) * nLevels); // 快速查找索引

        return obj;// 返回初始化完成的扫描对象

    }

    // 销毁多层级扫描对象（严格内存释放，防止泄漏）
    void scans_destroy(scans_obj * obj) {

        unsigned int iLevel;

         // 逐层级释放子模块资源
        for (iLevel = 0; iLevel < obj->nLevels; iLevel++) {
            // 释放空间坐标数据
            if (obj->points[iLevel] != NULL) {
                points_destroy(obj->points[iLevel]);
            }
            // 释放时延估计数据
            if (obj->tdoas[iLevel] != NULL) {
                tdoas_destroy(obj->tdoas[iLevel]);
            }
             // 释放空间增量数据
            if (obj->deltas[iLevel] != NULL) {
                deltas_destroy(obj->deltas[iLevel]);
            }
            // 释放空间索引结构
            if (obj->spatialindexes[iLevel] != NULL) {
                spatialindexes_destroy(obj->spatialindexes[iLevel]);
            }
             // 释放查找索引
            if (obj->indexes[iLevel] != NULL) {
                indexes_destroy(obj->indexes[iLevel]);
            }            

        }
        // 释放全局麦克风对配置
        if (obj->pairs != NULL) {
            pairs_destroy(obj->pairs);
        }
        // 释放层级指针数组
        free((void *) obj->points);
        free((void *) obj->tdoas);
        free((void *) obj->deltas);
        free((void *) obj->spatialindexes);
        free((void *) obj->indexes);
        // 释放主结构体
        free((void *) obj);

    }
