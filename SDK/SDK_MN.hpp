/**
 * 
 * MayeNano minimum version:   8.0.x.x
 * C++ minimum version:        C++17
 * Architecture requirement:   x64 (64-bit)
 * Recommended compiler:       MSVC v143 or later
 * 
 * 
 * ************************************************************************
 * [字符编码]
 * 
 * 所有可见字符串编码必须为 UTF-8
 * 
 * 
 * ************************************************************************
 * [线程与回调]
 * 
 * 1.     所有 SDK 回调均由主线程调用。
 * 2.     API 除明确标记为非线程安全外，均支持多线程调用。
 * 3. [!] 插件应避免在回调中执行耗时操作。
 * 4.     SDK 不保证回调之间不存在重入，除非另有说明。
 * 
 * 
 * ************************************************************************
 * [内存与生命周期约定]
 *
 * 1. 输入参数：
 *    默认由插件持有，MayeNano 在 API 调用期间或返回前复制所需数据。
 *    API 返回后，插件可释放或修改原始数据。
 *    如某个 API 存在特殊生命周期要求，以该 API 的说明为准。
 *
 * 2. 输出参数：
 *    由 API 分配的内存，必须使用对应的释放接口释放。
 *
 * 3. 托管数据：
 *    由 MayeNano 持有，插件不得修改或释放。
 *    有效期以对应 API 的说明为准。
 * 
 * 
 * ************************************************************************
 * [插件标识规范]
 * 
 * 插件ID 采用反向域名式命名规范，并使用固定前缀。
 * 
 * 1. 插件ID 必须以 "mn." 作为固定前缀，且前缀区分大小写。
 * 2. 插件ID 由多个标识段组成，以 "." 分隔。
 * 3. 每个标识段仅允许使用英文字母、数字及下划线。
 * 4. 每个标识段必须以英文字母开头。
 * 5. 插件ID 区分大小写。
 * 6. 插件ID、插件目录名、插件DLL文件名(不含扩展名) 必须完全一致。
 *
 * 目录结构：
 *   plugin/
 *     └── mn.example.myplugin/
 *           └── mn.example.myplugin.dll
 *
 * 示例：
 *      mn.example.myplugin          有效
 *      mn.author.filemanager        有效
 *      example.myplugin             缺少固定前缀
 *      mn.123plugin                 标识段不合法
 *      mn.my-plugin                 包含非法字符
 * 
 * 
**/




#ifndef INCLUDE_SDK_MN_HPP
#define INCLUDE_SDK_MN_HPP

#include <vector>
#include <string>
#include <string_view>
#include <algorithm>
#include <cstdint>
#include <cstddef>

#ifndef MN_SDK_VERSION
#define MN_SDK_VERSION  5    // SDK版本
#endif

#ifndef Null
#define Null    0
#endif

#ifndef False
#define False   0
#endif

#ifndef True
#define True    1
#endif


#ifndef MN_PLUGIN_EXPORT
#define MN_PLUGIN_EXPORT extern "C" __declspec(dllexport)
#endif




// Maye Nano - SDK
namespace mn {

    // API 操作码
    enum class api_code : unsigned int {
        Nil                     = 0,        // 未定义 (该操作码无任何功能)
    
        SubscribeEvent          = 101,      // 订阅事件
        UnsubscribeEvent        = 102,      // 退订事件
        UnsubscribeAllEvent     = 103,      // 退订所有
    
        MemCreate               = 120,      // 申请内存
        MemFree                 = 121,      // 释放内存
   

        GetVersion              = 300,      // 获取 Maye Nano 版本号，返回bool，param1: VERSION* [out]
        GetVersionString        = 301,      // 获取 Maye Nano 版本号，返回字符串
        

        OpenWindow              = 400,      // 打开指定窗口(mn::api::Window::***)
        LoadTheme               = 401,      // 加载主题文件(仅加载,不保存到配置文件)
        LoadLang                = 402,      // 加载语言文件(仅加载,不保存到配置文件)
        GetThemeFileName        = 403,      // 获取当前主题文件名                        - [非线程安全]
        GetLangFileName         = 404,      // 获取当前语言文件名                        - [非线程安全]
        IsMainWindowVisible     = 405,      // 主窗口是否已显示
        ShowMainWindow          = 406,      // 显示主窗口
        HideMainWindow          = 407,      // 隐藏主窗口
    
        GetSearchResultListPos  = 410,      // 获取搜索结果列表相对屏幕左上角坐标
        GetSearchResultListSize = 411,      // 获取搜索结果列表尺寸
        GetSearchResultListRect = 412,      // 获取搜索结果列表Rect(相对屏幕左上角)

        GetItemListPos          = 413,      // 获取项目列表相对屏幕左上角坐标
        GetItemListSize         = 414,      // 获取项目列表尺寸
        GetItemListRect         = 415,      // 获取项目列表Rect(相对屏幕左上角)


        AddCate                 = 500,      // 添加分类                                                           - [非线程安全]
        RemoveCate              = 501,      // 删除分类 (删除分类，同时删除其下的所有项目)                        - [非线程安全]
        UpdateCate              = 502,      // 编辑分类                                                           - [非线程安全]
        ExistsCate              = 503,      // 指定分类是否存在                                                   - [非线程安全]
        GetCate                 = 504,      // 获取分类                                                           - [非线程安全]
        FreeCate                = 505,      // 释放获取的分类
        GetCateList             = 506,      // 获取分类列表                                                       - [非线程安全]
        
        AddItem                 = 550,      // 添加项目                                                           - [非线程安全]
        RemoveItem              = 551,      // 删除项目 (如果是虚拟目录，则删除虚拟目录与虚拟目录下的所有子项)    - [非线程安全]
        UpdateItem              = 552,      // 编辑项目                                                           - [非线程安全]
        ExistsItem              = 553,      // 指定项目是否存在                                                   - [非线程安全]
        GetItem                 = 554,      // 获取项目                                                           - [非线程安全]
        FreeItem                = 555,      // 释放获取的项目
        GetItemList             = 556,      // 获取项目列表                                                       - [非线程安全]
        RunItem                 = 557,      // 运行项目                                                           - [非线程安全]

        GetCurCateId            = 580,      // 获取当前分类ID                                                     - [非线程安全]
        GetCurVirtualFolderId   = 581,      // 获取当前虚拟目录ID                                                 - [非线程安全]
    


        SearchExpandRegister    = 600,      // 注册搜索扩展项
        SearchExpandRemove      = 601,      // 移除搜索扩展项
        SearchExpandRemoveAll   = 602,      // 移除当前插件注册的所有搜索扩展项
        SearchGetExpandCount    = 603,      // 获取当前已注册的搜索扩展项数量


        SearchOpen                      = 610,      // 打开搜索 
        SearchIsOpen                    = 611,      // 搜索是否已打开
        SearchClose                     = 612,      // 关闭搜索
        SearchSetSearchText             = 613,      // 设置搜索关键词
        SearchGetSearchText             = 614,      // 获取当前搜索关键词                    - [非线程安全]
        SearchRefresh                   = 615,      // 刷新，主动触发当前搜索关键词重新匹配
        SearchResultPush                = 616,      // 添加搜索结果
        SearchResultPushAry             = 617,      // 批量添加搜索结果
        SearchResultUpdate              = 618,      // 更新搜索结果
        SearchResultRemove              = 619,      // 删除搜索结果
        SearchResultRemoveBySidPrefix   = 620,      // 删除搜索结果，根据sid前缀
        SearchResultClear               = 621,      // 清空搜索结果
        SearchResultSort                = 622,      // 搜索结果排序
        SearchGetResultCount            = 623,      // 获取当前搜索结果数量
        SearchCalcBoost                 = 624,      // 计算搜索匹配权重
        SearchGetListId                 = 625,      // 获取搜索列表Id
        SearchScrollToSelected          = 626,      // 滚动到当前选中项，使当前选中项显示在可视区域内
        SearchResultSelectedByIdx       = 627,      // 选中指定搜索结果，根据索引
        SearchResultSelectedBySid       = 628,      // 选中指定搜索结果，根据sid
        SearchGetResultSelectedIdx      = 629,      // 获取当前选中搜索结果索引
        SearchGetResultSelectedSid      = 630,      // 获取当前选中搜索结果sid
        SearchIsIndependent             = 631,      // 当前是否为独立搜索空间
        SearchIsCurrentExpandOwned      = 632,      // 当前独立搜索空间是否属于自身插件
        SearchGetCurrentExpandId        = 633,      // 获取当前搜索扩展项ID (eid)
        
        
        ClipboardSetTextA               = 800,      // 设置剪辑板文本A
        ClipboardSetTextW               = 801,      // 设置剪辑板文本W
        ClipboardSetTextU               = 802,      // 设置剪辑板文本U
        ClipboardGetTextA               = 803,      // 获取剪辑板文本A
        ClipboardGetTextW               = 804,      // 获取剪辑板文本W
        ClipboardGetTextU               = 805,      // 获取剪辑板文本U


        MessageShow                     = 850,      // 显示消息
        MessageUpdate                   = 851,      // 更新消息
        MessageClose                    = 852,      // 关闭消息


        GetHwndMain             = 1000,     // 获取主窗口句柄
        SetCfgItem              = 1100,     // 写配置项
        GetCfgItem              = 1101,     // 读配置项
    
        InputBoxA               = 1200,     // 弹出输入框
        InputBoxW               = 1201,     // 弹出输入框
        InputBoxU8              = 1202,     // 弹出输入框


        PluginGetSelfId             = 5000,     // 获取自身ID
        PluginGetSelfDir            = 5001,     // 获取自身目录
        PluginOpenSettingPage       = 5029,     // 打开设置页面                                - [非线程安全]
        PluginIsLoaded		        = 5030,     // 指定插件是否已加载                          - [非线程安全]
        PluginIsEnabled		        = 5031,     // 指定插件是否已启用                          - [非线程安全]
        PluginIsAvailable           = 5032,     // 指定插件是否存在且可调用(已启用且已加载)    - [非线程安全]
        PluginGetInfo               = 5033,     // 获取指定插件的基本信息                      - [非线程安全]
        PluginFreeInfo              = 5034,     // 释放获取指定插件的基本信息
        PluginGetPluginList	        = 5035,     // 获取已加载插件列表                          - [非线程安全]
        

        PluginRequest                   = 5050,     // 向指定插件发送调用请求                      - [非线程安全]
        PluginRequestAsync              = 5051,     // 异步向指定插件发送调用请求                  - [非线程安全]
        PluginRequestAsyncWait          = 5052,     // 等待异步请求完成                            - [非线程安全]
        PluginRequestAsyncGetResult     = 5053,     // 异步请求获取返回                            - [非线程安全]
        PluginRequestAsyncCancel        = 5054,     // 取消异步请求                            - [非线程安全]


        ControlSameLine                 = 6000,     // 控件-SameLine              - [非线程安全]
        ControlDummy                    = 6001,     // 控件-Dummy                 - [非线程安全]
        ControlNewLine                  = 6002,     // 控件-NewLine               - [非线程安全]

        ControlText                     = 6010,     // 控件-标签                  - [非线程安全]
        ControlTextWrap                 = 6011,     // 控件-标签-支持自动换行     - [非线程安全]
        ControlButton                   = 6012,     // 控件-按钮                  - [非线程安全]
        ControlInput                    = 6013,     // 控件-输入框                - [非线程安全]
        ControlInputMultiline           = 6014,     // 控件-输入框多行            - [非线程安全]
        ControlInputMultilineResize     = 6015,     // 控件-输入框多行可调       - [非线程安全]
        ControlCheckbox                 = 6016,     // 控件-复选框                - [非线程安全]
        ControlCombo                    = 6017,     // 控件-下拉选择框            - [非线程安全]
        ControlCombo2                   = 6018,     // 控件-下拉选择框            - [非线程安全]

        ControlSettingNewRow            = 6500,     // 开启新行，并设置绘制列     - [非线程安全]
        ControlSettingTitle             = 6501,     // 控件-设置页-标题           - [非线程安全]
        ControlSettingInput             = 6502,     // 控件-设置页-输入框         - [非线程安全]
        ControlSettingCheckbox          = 6503,     // 控件-设置页-复选框         - [非线程安全]
        ControlSettingCombo             = 6504,     // 控件-设置页-下拉选择框     - [非线程安全]
        ControlSettingCombo2            = 6505,     // 控件-设置页-下拉选择框     - [非线程安全]
        ControlSettingSlider            = 6506,     // 控件-设置页-滑块           - [非线程安全]



    };


    struct POINT {
        long x;
        long y;
    };
    struct RECT {
        long left;
        long top;
        long right;
        long bottom;
    };


    using PFN_VOID          = void (*)();
    using PFN_CONST_RECT    = void (*)(const mn::RECT* rect);
    using PFN_API           = void* (*)(void* ctx, mn::api_code op, void* p1, void* p2, void* p3, void* p4, void* p5, void* p6);



    // 插件基本信息
    struct PLUGIN_INFO {
        unsigned int    sdk_version = Null;     //    SDK 版本，与 MayeNano 当前支持的 SDK 版本不兼容时，插件将被拒绝加载。

        const char*     name        = Null;     // u8 名称
        const char*     description = Null;     // u8 描述

        const char*     version     = Null;     // u8 版本
        const char*     author      = Null;     // u8 作者
        const char*     email       = Null;     // u8 电子信箱
        const char*     homepage    = Null;     // u8 主页地址

        PFN_VOID        fnLoad      = Null;     //    callback 插件加载，插件首次加载时触发，若 MayeNano 启动时插件未启用，则在后续启用事件前触发。生命周期内仅触发一次。[必须提供]
        PFN_VOID        fnDestroy   = Null;     //    callback 插件销毁，仅在 MayeNano 即将退出时触发，插件单独禁用时不会触发。  [可选]

        void*           reserved_0  = Null;     //    保留字段
        void*           reserved_1  = Null;     //    保留字段
    };
    




    inline PFN_API      _MN_API_FN  = Null;        // API Ptr
    inline void*        _MN_CTX     = Null;        // Plugin Context




    inline void* toPtr(const char* ptr) {
        return const_cast<void*>(static_cast<const void*>(ptr));
    }
    inline void* toPtr(unsigned int ptr) {
        return reinterpret_cast<void*>(static_cast<uintptr_t>(ptr));
    }
    inline void* toPtr(unsigned long ptr) {
        return reinterpret_cast<void*>(static_cast<uintptr_t>(ptr));
    }
    inline void* toPtr(unsigned long long ptr) {
        return reinterpret_cast<void*>(static_cast<uintptr_t>(ptr));
    }
    inline void* toPtr(int ptr) {
        return reinterpret_cast<void*>(static_cast<intptr_t>(ptr));
    }
    inline void* toPtr(long ptr) {
        return reinterpret_cast<void*>(static_cast<intptr_t>(ptr));
    }
    inline void* toPtr(long long ptr) {
        return reinterpret_cast<void*>(static_cast<intptr_t>(ptr));
    }
    inline void* toPtr(bool ptr) {
        return reinterpret_cast<void*>(static_cast<uintptr_t>(ptr ? True : False));
    }

    inline char* toCharPtr(void* ptr) {
        return static_cast<char*>(ptr);
    }
    inline const char* toConstCharPtr(void* ptr) {
        return static_cast<const char*>(ptr);
    }
    inline int toInt(void* ptr) {
        return static_cast<int>(reinterpret_cast<intptr_t>(ptr));
    }
    inline unsigned int toUInt(void* ptr) {
        return static_cast<unsigned int>(reinterpret_cast<uintptr_t>(ptr));
    }
    inline long toLong(void* ptr) {
        return static_cast<long>(reinterpret_cast<intptr_t>(ptr));
    }
    inline long long toLongLong(void* ptr) {
        return static_cast<long long>(reinterpret_cast<intptr_t>(ptr));
    }
    inline unsigned long toULong(void* ptr) {
        return static_cast<unsigned long>(reinterpret_cast<uintptr_t>(ptr));
    }
    inline unsigned long long toULongLong(void* ptr) {
        return static_cast<unsigned long long>(reinterpret_cast<uintptr_t>(ptr));
    }
    inline bool toBool(void* ptr) {
        return ptr != False;
    }
  



    inline void* Call(mn::api_code op, void* param_1 = Null, void* param_2 = Null, void* param_3 = Null, void* param_4 = Null, void* param_5 = Null, void* param_6 = Null) {
        if (!_MN_API_FN || !_MN_CTX) return Null;
        return _MN_API_FN(_MN_CTX, op, param_1, param_2, param_3, param_4, param_5, param_6);
    }


    // Api
    namespace api {

        // 版本信息
        struct VERSION {
            unsigned int major      = Null; // 主
            unsigned int minor      = Null; // 次
            unsigned int revision   = Null; // 修正
            unsigned int build      = Null; // 构建
        };


        // 窗口
        enum class Window : unsigned int {

            BuildInfo   = 100,      // 构建信息     [param: Null]
            Update      = 101,      // 更新窗口     [param: Null]

            Set         = 102,      // 设置         [param: Null]
            EditCate    = 103,      // 编辑-分类    [unsigned int param: 分类ID] 
            EditItem    = 104,      // 编辑-项目    [unsigned int param: 项目ID]

            BuiltIn     = 105,      // 内置项目     [param: Null]

            HotKeyView  = 106,      // 热键预览     [param: Null]
            ThemeEdit   = 107,      // 主题编辑     [param: Null]

            Taskmgr     = 108,      // 任务管理器   [param: Null]
            Taskschd    = 109,      // 任务计划     [param: Null]

        };



        // 获取 API 返回的字符串，指定缓冲区尺寸
        // 
        // @param op API 编号
        // @return std::string
        inline std::string GetApiString(mn::api_code op, size_t bufSize = 256) {
            std::string buf(bufSize, '\0');
            size_t ws = (size_t)Call(op, buf.data(), toPtr(buf.size()));
            buf.resize((std::min)(ws, buf.size()));
            return buf;
        }

        // 获取 API 返回的字符串，自动获取所需缓冲区大小
        // 
        // @param op API 编号
        // @return std::string
        inline std::string GetApiStringAuto(mn::api_code op) {

            unsigned int size = toUInt(Call(op, Null, Null));
            
            if (
                size == 0 ||
                size > 0xffffffff - 2u // UINT_MAX - 2
                ) {
                return {};
            }

            std::string buf(static_cast<size_t>(size) + 2, '\0');

            if (
                size != toUInt(Call(op, buf.data(), toPtr(size)))
                ) {
                return {};
            }

            buf.resize(size);

            return buf;
            
        }
        inline std::wstring GetApiStringAutoW(mn::api_code op) {

            unsigned int size = toUInt(Call(op, Null, Null));

            if (
                size == 0 ||
                size > 0xffffffff - 2u // UINT_MAX - 2
                ) {
                return {};
            }

            std::wstring buf(static_cast<size_t>(size) + 2, '\0');

            if (
                size != toUInt(Call(op, buf.data(), toPtr(size)))
                ) {
                return {};
            }

            buf.resize(size);

            return buf;

        }



        // 申请内存
        // 
        // @param size 申请的内存大小（字节）
        // @return 成功返回指针，失败返回 Null
        inline void* MemCreate(unsigned long size) {
            return Call(mn::api_code::MemCreate, toPtr(size));
        }

        // 释放由 MemCreate 申请的内存
        // 
        // @param ptr 需要释放的地址
        // @return void
        inline void MemFree(void* ptr) {
            Call(mn::api_code::MemFree, ptr);
        }




        // 获取主窗口句柄
        // 
        // @return void* HWND
        inline void* GetHwndMain() {
            return Call(mn::api_code::GetHwndMain);
        }

        // 获取 Maye Nano 版本号
        // 
        // @return 返回结构体
        inline mn::api::VERSION GetVersion() {

            mn::api::VERSION version{};
            if (Call(mn::api_code::GetVersion, &version)) {
                return version;
            }

            return {};
        }

        // 获取 Maye Nano 版本号
        // 
        // @return 如:"1.0.0.1"
        inline std::string GetVersionString() {
            return GetApiStringAuto(mn::api_code::GetVersionString);
        }

        


        // 打开指定窗口
        // 
        // @param ow    要打开的窗口
        // @param param 传递的参数，详见 mn::api::Window::***
        // @return bool
        inline bool OpenWindow(mn::api::Window ow, void* param = Null) {
            return Call(mn::api_code::OpenWindow, reinterpret_cast<void*>(static_cast<uintptr_t>(ow)), param);
        }

        // 加载指定主题文件(仅加载,不保存到配置文件)
        // 
        // @param themeFileName [u8]要载入的主题文件名(含后缀)
        // @return void
        inline void LoadTheme(const char* themeFileName) {
            Call(mn::api_code::LoadTheme, toPtr(themeFileName));
        }

        // 加载指定语言文件(仅加载,不保存到配置文件)
        // 
        // @param langFileName [u8]要载入的语言文件名(含后缀)
        // @return void
        inline void LoadLang(const char* langFileName) {
            Call(mn::api_code::LoadLang, toPtr(langFileName));
        }





        // 获取当前主题文件名
        // 
        // <非线程安全>
        // 
        // @return [u8] 当前主题文件名(含后缀)，如设置为Default则返回空字符串
        inline std::string GetThemeFileName() {
            return GetApiStringAuto(mn::api_code::GetThemeFileName);
        }

        // 获取当前语言文件名
        // 
        // <非线程安全>
        // 
        // @return [u8] 当前语言文件名(含后缀)，如设置为Auto则返回空字符串
        inline std::string GetLangFileName() {
            return GetApiStringAuto(mn::api_code::GetLangFileName);
        }







        // 主窗口是否已显示
        // @return 主窗口已显示返回 true，否则返回 false
        inline bool IsMainWindowVisible() {
            return Call(mn::api_code::IsMainWindowVisible);
        }

        // 显示主窗口
        inline void ShowMainWindow() {
            Call(mn::api_code::ShowMainWindow, toPtr(false));
        }
        // 显示主窗口-异步
        inline void ShowMainWindowAsync() {
            Call(mn::api_code::ShowMainWindow, toPtr(true));
        }

        // 隐藏主窗口
        inline void HideMainWindow() {
            Call(mn::api_code::HideMainWindow, toPtr(false));
        }
        // 隐藏主窗口-异步
        inline void HideMainWindowAsync() {
            Call(mn::api_code::HideMainWindow, toPtr(true));
        }






        // 获取搜索结果列表相对屏幕左上角坐标
        // 
        // [i] 仅当主窗口可见且搜索页面处于打开状态时，返回值才准确；否则返回最后一次有效数据。
        // [i] 调用后必须检查返回值，确认其为 true 后方可使用输出数据。
        // 
        // @param pt [out] 输出坐标
        // @return bool
        inline bool GetSearchResultListPos(mn::POINT* pt) {
            return Call(mn::api_code::GetSearchResultListPos, pt);
        }

        // 获取搜索结果列表尺寸
        // 
        // [i] 仅当主窗口可见且搜索页面处于打开状态时，返回值才准确；否则返回最后一次有效数据。
        // [i] 调用后必须检查返回值，确认其为 true 后方可使用输出数据。
        // 
        // @param pt [out] 输出尺寸，x 为宽度，y 为高度。
        // @return bool
        inline bool GetSearchResultListSize(mn::POINT* pt) {
            return Call(mn::api_code::GetSearchResultListSize, pt);
        }

        // 获取搜索结果列表Rect(相对屏幕左上角)
        // 
        // [i] 仅当主窗口可见且搜索页面处于打开状态时，返回值才准确；否则返回最后一次有效数据。
        // [i] 调用后必须检查返回值，确认其为 true 后方可使用输出数据。
        // 
        // @param rect [out] 输出矩形区域
        // @return bool
        inline bool GetSearchResultListRect(mn::RECT* rect) {
            return Call(mn::api_code::GetSearchResultListRect, rect);
        }


        // 获取项目列表相对屏幕左上角坐标
        // 
        // [i] 仅当主窗口可见且搜索页面处于关闭状态时，返回值才准确；否则返回最后一次有效数据。
        // [i] 调用后必须检查返回值，确认其为 true 后方可使用输出数据。
        // 
        // @param pt [out] 输出坐标
        // @return bool
        inline bool GetItemListPos(mn::POINT* pt) {
            return Call(mn::api_code::GetItemListPos, pt);
        }

        // 获取项目列表尺寸
        // 
        // [i] 仅当主窗口可见且搜索页面处于关闭状态时，返回值才准确；否则返回最后一次有效数据。
        // [i] 调用后必须检查返回值，确认其为 true 后方可使用输出数据。
        // 
        // @param pt [out] 输出尺寸，x 为宽度，y 为高度。
        // @return bool
        inline bool GetItemListSize(mn::POINT* pt) {
            return Call(mn::api_code::GetItemListSize, pt);
        }

        // 获取项目列表Rect(相对屏幕左上角)
        // 
        // [i] 仅当主窗口可见且搜索页面处于关闭状态时，返回值才准确；否则返回最后一次有效数据。
        // [i] 调用后必须检查返回值，确认其为 true 后方可使用输出数据。
        // 
        // @param rect [out] 输出矩形区域
        // @return bool
        inline bool GetItemListRect(mn::RECT* rect) {
            return Call(mn::api_code::GetItemListRect, rect);
        }



    }


    // 剪辑板
    namespace clipboard{

        // 设置剪贴板文本 ANSI
        // @param str 要设置的文本
        // @return true 设置成功; false 设置失败;
        inline bool SetTextA(const char* str) {
            return Call(mn::api_code::ClipboardSetTextA, toPtr(str));
        }

        // 设置剪贴板文本 UTF-16
        // @param str 要设置的文本
        // @return true 设置成功; false 设置失败;
        inline bool SetTextW(const wchar_t* str) {
            return Call(mn::api_code::ClipboardSetTextW, toPtr(str));
        }

        // 设置剪贴板文本 UTF-8
        // @param str 要设置的文本
        // @return true 设置成功; false 设置失败;
        inline bool SetTextU(const char* str) {
            return Call(mn::api_code::ClipboardSetTextU, toPtr(str));
        }


        // 获取剪贴板文本 ANSI
        inline std::string GetTextA() {
            return mn::api::GetApiStringAuto(mn::api_code::ClipboardGetTextA);
        }

        // 获取剪贴板文本 UTF-16
        inline std::wstring GetTextW() {
            return mn::api::GetApiStringAutoW(mn::api_code::ClipboardGetTextW);
        }

        // 获取剪贴板文本 UTF-8
        inline std::string GetTextU() {
            return mn::api::GetApiStringAuto(mn::api_code::ClipboardGetTextU);
        }


    }


    // 消息提示
    namespace message {

        // 消息类型
        enum class type : unsigned char {
            Info        = 1,
            Success     = 2,
            Warning     = 3,
            Error       = 4,
            Primary     = 5,
        };

        // 显示位置
        enum class position : unsigned char {
            TopLeft         = 0,
            TopCenter       = 1,
            TopRight        = 2,
            BottomLeft      = 3,
            BottomCenter    = 4,
            BottomRight     = 5,
        };

        // 选项
        struct options {
            mn::message::type       type        = mn::message::type::Info;              // 消息类型
            mn::message::position   position    = mn::message::position::BottomCenter;  // 显示位置

            unsigned int            duration    = 1500;         //    显示时间，单位为毫秒。为 0 则不会自动关闭
            bool                    showClose   = false;        //    是否显示关闭按钮

            const char*             message         = Null;     // u8 主文本：默认一行，超出宽度或包含换行时自动换行。
            const char*             messageDetail   = Null;     // u8 次级文本：非空时显示在主文本下方。

            void*                   reserved_0      = Null;     //    保留字段
            void*                   reserved_1      = Null;     //    保留字段
        };


        // 显示消息
        // API 返回后即可释放传入的数据，SDK 内部自动copy数据。
        //
        // @param options   消息数据
        // @return 成功返回消息ID，失败返回0
        inline unsigned int Show(const mn::message::options& options) {
            return toUInt(Call(mn::api_code::MessageShow, const_cast<mn::message::options*>(&options)));
        }
        inline unsigned int Show(const char* message = Null, const char* messageDetail = Null, mn::message::type type = mn::message::type::Info, unsigned int duration = 1500) {
            mn::message::options o{};
            o.type = type;
            o.position = mn::message::position::BottomCenter;
            o.duration = duration;
            o.message = message;
            o.messageDetail = messageDetail;
            return Show(o);
        }


        // 更新消息
        // API 返回后即可释放传入的数据，SDK 内部自动copy数据。
        //
        // @param id        消息 ID
        // @param options   待更新数据
        // @return 成功返回true
        inline bool Update(unsigned int id, const mn::message::options& options) {
            return toBool(Call(mn::api_code::MessageUpdate, mn::toPtr(id), const_cast<mn::message::options*>(&options)));
        }

        // 关闭消息
        //
        // @param id 消息 ID 
        inline void Close(unsigned int id) {
            Call(mn::api_code::MessageClose, mn::toPtr(id));
        }


        inline unsigned int Success(const char* message = Null, const char* messageDetail = Null) {
            return Show((message ? message : "Success"), messageDetail, mn::message::type::Success);
        }
        inline unsigned int Error(const char* message = Null, const char* messageDetail = Null) {
            return Show((message ? message : "Error"), messageDetail, mn::message::type::Error);
        }
        inline unsigned int Info(const char* message = Null, const char* messageDetail = Null) {
            return Show(message, messageDetail, mn::message::type::Info);
        }
        inline unsigned int Warning(const char* message = Null, const char* messageDetail = Null) {
            return Show(message, messageDetail, mn::message::type::Warning);
        }
        inline unsigned int Primary(const char* message = Null, const char* messageDetail = Null) {
            return Show(message, messageDetail, mn::message::type::Primary);
        }


    }


    // 菜单
    namespace menu {

        struct ITEM;
        struct LIST;

        // 菜单类型
        enum class type : unsigned int {
            // 未定义
            Nil                 = 0,


            // 分类菜单
            // param = unsigned int  当前分类ID
            Cate                = 100,

            // 项目菜单
            // param = unsigned int  当前项目ID
            Item                = 101,

            // 分类菜单-空白区域
            // param = Null
            CateBlankArea       = 102,

            // 项目菜单-空白区域
            // param = Null
            ItemBlankArea       = 103,

            // 项目批量操作菜单
            // param = Null
            ItemBatch           = 104,


            // 搜索结果-常规项目菜单（非插件提供）
            // param = unsigned int  当前项目ID
            Search              = 105,

            // 搜索结果-插件项目菜单 (由 mn::search::PushResult/PushResultArray 创建的结果项目)
            // param = const char*   搜索结果ID (mn::search::ITEM.sid)
            SearchPluginItem    = 106,

            // 搜索结果-插件拓展项 (由 mn::search::RegisterExpand 注册的搜索扩展项)
            // param = unsigned int   搜索结果ID (mn::search::SEARCH_EXPAND.eid)
            SearchPluginExpand  = 107,


            // 主窗口-顶部主菜单
            // param = Null
            Top                 = 110,

            // 主窗口-顶部快速设置菜单
            // param = Null
            TopQuick            = 111,
        };

        // 菜单打开前
        // 
        // bool _MN_MenuBeforeOpen(mn::menu::type type, void* param, long x, long y);
        // 
        // @param type      mn::menu::type::***
        // @param param     参数，具体类型取决于 mn::menu::type::*** 对应值。
        // @param x         建议显示位置 X 坐标
        // @param y         建议显示位置 Y 坐标
        // @return 是否允许菜单创建，true 表示允许，false 表示禁止。
        using PFN_BEFORE_OPEN = bool (*)(mn::menu::type type, void* param, long x, long y);

        // 菜单创建
        // 
        // 根据菜单类型创建对应的菜单项，并通过 itemList 设置菜单列表。
        // 
        // 每次菜单创建过程会触发两次回调: 
        //   1. isCleanup = false: 创建菜单项并设置菜单列表。
        //   2. isCleanup = true : 清理本次创建过程中产生的缓存数据。
        // 
        // bool _MN_MenuItemCreate(bool isCleanup, mn::menu::type type, void* param, mn::menu::LIST* itemList);
        // 
        // @param isCleanup 是否执行清理操作，true=释放本次创建过程中产生的缓存数据(没有可忽略); false=创建菜单item;
        // @param type      mn::menu::type::***
        // @param param     参数，具体类型取决于 mn::menu::type::*** 对应值。
        // @param itemList  菜单列表指针，用于设置需要显示的菜单项，仅当 isCleanup = false 时有效。
        // 
        // @return 是否成功设置菜单列表: true 已成功设置菜单列表，false 未设置菜单列表。
        using PFN_CREATE = bool (*)(bool isCleanup, mn::menu::type type, void* param, mn::menu::LIST* itemList);
        
        // 菜单项点击回调
        //
        // 当用户点击菜单项时触发，用于处理对应菜单项的点击操作。
        // 
        // void _MN_MenuItemCallback(mn::menu::type type, mn::menu::ITEM* item, void* param);
        //
        // @param type      菜单类型，具体类型请参考 mn::menu::type。
        // @param item      被点击的菜单项指针，具体结构请参考 mn::menu::ITEM。
        // @param param     参数，具体类型取决于 mn::menu::type::*** 对应值。
        using PFN_ITEM_CALLBACK = void (*)(mn::menu::type type, mn::menu::ITEM* item, void* param);
        
        // Menu Item
        // 需确保在要求释放前保证数据有效
        struct ITEM {
            unsigned int    idMenu          = Null;		//    菜单项Id (用于识别点击哪个)
            unsigned int    idParentMenu    = Null;     //    父级菜单项Id (Null 表示顶级菜单项；非 Null 时，菜单项将作为指定父级菜单项的子菜单项)
            const char*     icon            = Null;     //    图标 (保留，未开放)
            const char*     name            = Null;     // u8 名称
            bool            selected        = false;    //    是否选择 (MayeNano不维护选择状态，需插件自行管理)
            bool            enabled         = true;     //    是否启用 (禁用或启用，false 时不可点击)

            mn::menu::PFN_ITEM_CALLBACK fn          = Null; // 点击菜单项目时的回调
            void*                       userData    = Null; // 用户自定义参数，回调时通过 item->userData 获取，内存管理由插件负责，必须确保其在使用期间有效。
        };

        // Menu Item List
        // 需确保在要求释放前保证数据有效
        struct LIST {
            mn::menu::ITEM* items = Null;  // 指向 mn::menu::ITEM 的 Array
            unsigned int    count = Null;  // items Array 的数量
        };

        
    }


    // 搜索
    namespace search {

        // 搜索重新匹配
        // 搜索关键词变更时触发，用于重新匹配搜索结果。
        // 关键词为空或当前处于搜索扩展项的独立搜索空间时，不会触发此事件。
        // 事件触发前，MayeNano 会自动清理搜索页面所有搜索结果。
        // 事件在搜索结果匹配前触发，回调中填充的结果将自动参与后续匹配与排序，无需单独调用结果排序接口。
        // 
        // 建议使用 mn::search::CalcBoost 计算搜索结果的匹配权重。
        // 
        // void _MN_Search_Rematch(unsigned int searchListId, const char* searchText, const char* searchTextLow);
        // 
        // @param searchListId      搜索列表Id，用于标识当前搜索列表。每次发起新一轮搜索时递增，同一轮搜索触发的所有回调与API共享此 ID，MayeNano 运行期间全局递增。此值永远不为0
        // @param searchText     u8 搜索框的内容
        // @param searchTextLow  u8 搜索框的内容 (小写)
        using PFN_REMATCH = void (*)(unsigned int searchListId, const char* searchText, const char* searchTextLow);

        // 搜索结果选中项改变
        // 
        // void _MN_Search_SelectedChanged(unsigned int searchListId, unsigned int eid, long idx, const char* sid);
        // 
        // @param searchListId      搜索列表Id，用于标识当前搜索列表。每次发起新一轮搜索时递增，同一轮搜索触发的所有回调与API共享此 ID，MayeNano 运行期间全局递增。此值永远不为0
        // @param eid               搜索扩展项Id
        // @param idx               搜索结果在列表中的索引，从 0 开始 (第一项为 0，第二项为 1，以此类推)，-1表示没有选中搜索结果
        // @param sid               搜索结果Id (mn::search::ITEM.sid)
        using PFN_SELECTED_CHANGED = void (*)(unsigned int searchListId, unsigned int eid, long idx, const char* sid);
        
        // 搜索扩展项回调，匹配类型
        enum class EXPAND_MATCH_TYPE : unsigned int {
            Key     = 1,    // keys  关键词匹配，通常来自"独立搜索空间"
            Regex   = 2,    // regex 正则表达式匹配，通常来自"全局搜索空间"
        };

        // 搜索扩展项，匹配回调
        // 当搜索关键词与扩展项的匹配规则相匹配，且搜索内容发生变化时触发。
        // 回调触发前，MayeNano 会自动清理搜索页面所有搜索结果。
        // 
        // void _MN_Search_ExpandMatch(unsigned int searchListId, unsigned int eid, mn::search::EXPAND_MATCH_TYPE matchType, const char* searchText, const char* searchTextLow);
        // 
        // @param searchListId      搜索列表Id，用于标识当前搜索列表。每次发起新一轮搜索时递增，同一轮搜索触发的所有回调与API共享此 ID，MayeNano 运行期间全局递增。此值永远不为0
        // @param eid               搜索扩展项Id
        // @param matchType         匹配类型，Key 表示普通关键词匹配，Regex 表示正则表达式匹配
        // @param searchText     u8 搜索框的内容[不包含前缀]
        // @param searchTextLow  u8 搜索框的内容[不包含前缀](小写)
        using PFN_EXPAND_MATCH = void (*)(unsigned int searchListId, unsigned int eid, mn::search::EXPAND_MATCH_TYPE matchType, const char* searchText, const char* searchTextLow);

        // 搜索ItemAction(执行自定义函数)
        // 
        // int _MN_Search_ItemAction(unsigned int searchListId, const char* sid, const char* searchText, void* userData);
        // 
        // @param searchListId     搜索列表Id，用于标识当前搜索列表。每次发起新一轮搜索时递增，同一轮搜索触发的所有回调与API共享此 ID，MayeNano 运行期间全局递增。此值永远不为0
        // @param sid              搜索结果Id (mn::search::ITEM.sid)
        // @param searchText    u8 搜索框的内容
        // @param userData         用户自定义参数 (mn::search::ITEM.action_callback_userData)
        // 
        // @return 返回 Null 执行默认后续动作，返回 True 阻止关闭主窗口与搜索页面
        using PFN_ITEMACTION = int(*)(unsigned int searchListId, const char* sid, const char* searchText, void* userData);

        // 独立搜索空间事件
        // 
        // void _MN_Search_IndependentSpace(bool isEnter, unsigned int eid);
        // 
        // @param isEnter           事件类型：true=进入，false=退出
        // @param eid               搜索扩展项Id
        using PFN_INDEPENDENT_SPACE = void (*)(bool isEnter, unsigned int eid);

        // 搜索 Item - Action
        enum class ITEM_ACTION : unsigned int {
            Nil         = 0,        // 不执行任何操作
            Copy        = 101,      // 复制                  [ action_string: Copy String (string-u8) ]
            NewKey      = 102,      // 设置新的搜索关键词    [ action_string: New Keyword (string-u8) ]
            Cmd         = 103,      // 执行 cmd 命令         [ action_string: Exec Cmdline (string-u8) ]
            Run         = 104,      // 执行 运行 命令        [ action_string: Run Name (string-u8) ]
            Callback    = 105,      // 执行自定义函数        [ action_callback: mn::search::PFN_ITEMACTION, action_callback_userData: 自定义参数 ]
        };


        // 搜索扩展项
        // 独立搜索空间，仅展示当前扩展项通过匹配回调添加的搜索结果。
        // 全局搜索空间，展示当前扩展项添加的搜索结果，以及其他插件或全局搜索产生的结果。
        // keys 与 regex 允许同时设置，两者独立生效，根据 fnMatch 的参数 matchType 区分。
        struct SEARCH_EXPAND {
            unsigned int            eid                 = Null;     //    搜索扩展项Id (允许重复，可选)
            unsigned int            boost               = Null;     //    搜索结果权重，数值越大排序越靠前

            const char*             name                = Null;     // u8 名称
            const char*             desc                = Null;     // u8 描述
            const char*             hint                = Null;     // u8 输入框默认提示

            const char*             icon                = Null;     //    图标文件路径（相对于插件目录）
            const unsigned char*    iconBuf             = Null;     //    图标图片数据 [标准图片] (优先级高于icon)，数据必须保持有效，直至搜索扩展项移除。
            int                     iconBufLen          = Null;     //    图标图片数据长度

            const char*             keys                = Null;     // u8 关键字列表，不区分大小写，匹配成功时为: <独立搜索空间> [以 \0 作为分隔 \0\0 作为结束符] (可选，keys与regex必须保证设置其中一个)
            const char*             regex               = Null;     //    正则匹配，非必要请勿使用，匹配成功时为: <全局搜索空间> (可选，keys与regex必须保证设置其中一个)
            bool                    isRegexFullMatch    = false;    //    正则匹配匹配模式，true=全文精准匹配，false=搜索子串匹配，

            mn::search::PFN_EXPAND_MATCH    fnMatch     = Null;     //    搜索匹配回调 (匹配成功且搜索内容变化时触发)
        };

        // Item Flags
        enum ITEM_FLAGS : unsigned int {
            Nil = 0,
            FlagItem_NameWrap   = 1 << 1,       // 显示名称自动换行 (作用于 name)

            FlagItem_Title      = 1 << 10,      // 类型为标题
            FlagItem_Divider    = 1 << 11,      // 类型为分隔线(支持设置标题)
            
        };

        // 搜索结果 Item
        struct ITEM {
            const char*                 sid         = Null;                         //    搜索结果Id (允许重复)，可选
            unsigned int                boost       = Null;                         //    搜索结果权重，数值越大排序越靠前(独立搜索空间内可按需设置，全局搜索空间建议不超过 2000)
            
            mn::search::ITEM_FLAGS      flags       = mn::search::ITEM_FLAGS::Nil;  //    mn::search::ITEM_FLAGS::***

            const char*                 name        = Null;                         // u8 名称
            const char*                 nameSub     = Null;                         // u8 名称-二级

            const char*                 icon        = Null;                         //     图标文件路径（相对于插件目录）
            const unsigned char*        iconBuf     = Null;                         //     图标图片数据 [标准图片] (优先级高于icon)，数据必须保持有效，直至添加搜索结果的函数返回。
            int                         iconBufLen  = Null;                         //     图标图片数据长度

            mn::search::ITEM_ACTION     action                      = mn::search::ITEM_ACTION::Nil; //    执行动作类型 (mn::search::ITEM_ACTION::***)
            const char*                 action_string               = Null;                         // u8 动作参数-字符串    (具体含义由 action 决定)
            mn::search::PFN_ITEMACTION  action_callback             = Null;                         //    动作参数-自定义回调 (仅 Callback 类型使用)
            void*                       action_callback_userData    = Null;                         //    动作参数-自定义参数，按原始指针传递，不会复制指向的数据
            
        };


        // 注册搜索扩展项
        // 每个搜索扩展项均拥有独立的搜索匹配回调 (fn_match)，可实现自定义搜索匹配逻辑。
        // 
        // 独立搜索空间：仅展示当前扩展项通过匹配回调添加的搜索结果。
        // 全局搜索空间：展示当前扩展项添加的搜索结果，以及其他插件或全局搜索产生的结果。
        // 
        // 当搜索关键词为空时，该扩展项默认显示在搜索扩展列表中。
        // 
        // API 返回后即可释放传入的数据，SDK 内部会自动复制所需数据。
        // 
        // @param it 搜索扩展项配置
        // @return bool
        inline bool RegisterExpand(const SEARCH_EXPAND& it) {
            return Call(
                mn::api_code::SearchExpandRegister,
                const_cast<SEARCH_EXPAND*>(&it)
            );
        }
        inline bool RegisterExpand(const SEARCH_EXPAND* it) {
            return Call(
                mn::api_code::SearchExpandRegister,
                const_cast<SEARCH_EXPAND*>(it)
            );
        }

        // 移除搜索扩展项
        // 
        // @param eid 搜索扩展项Id，移除所有 eid 与指定值相同的搜索扩展项。
        // @return bool
        inline bool RemoveExpand(unsigned int eid) {
            return Call(
                mn::api_code::SearchExpandRemove,
                toPtr(eid)
            );
        }

        // 移除当前插件注册的所有搜索扩展项
        // 
        // @return bool
        inline bool RemoveExpandAll() {
            return Call(mn::api_code::SearchExpandRemoveAll);
        }


        // 获取当前已注册的搜索扩展项数量
        // 
        // @return 当前数量
        inline unsigned int GetExpandCount() {
            return toUInt(Call(mn::api_code::SearchGetExpandCount));
        }




        // 打开搜索
        // 
        // @param str u8 搜索关键词，Null 表示展示默认列表
        // @return bool 是否成功打开搜索
        inline bool Open(const char* str = Null) {
            return Call(mn::api_code::SearchOpen, toPtr(str));
        }

        // 搜索是否已打开
        // 
        // @return bool
        inline bool IsOpen() {
            return Call(mn::api_code::SearchIsOpen);
        }

        // 关闭搜索
        // 
        // @return bool 是否关闭成功
        inline bool Close() {
            return Call(mn::api_code::SearchClose);
        }

        // 设置搜索关键词，并触发重新匹配
        // 
        // [i] 仅在搜索页面处于打开状态时生效。
        // 
        // @param str u8 搜索关键词
        // @return bool 是否设置成功
        inline bool SetSearchText(const char* str) {
            return Call(mn::api_code::SearchSetSearchText, toPtr(str));
        }

        // 获取当前搜索关键词
        // 
        // [i] 仅在搜索页面处于打开状态时生效。
        // [i] 多线程写入读取不保证准确性。
        // 
        // <非线程安全>
        // 
        // @return std::string u8 当前搜索关键词
        inline std::string GetSearchText() {
            return api::GetApiStringAuto(mn::api_code::SearchGetSearchText);
        }
        
        // 刷新搜索
        // 主动触发当前搜索关键词重新匹配
        // 
        // [i] 仅在搜索页面处于打开状态时生效。
        // [i] 仅支持当前插件所属的独立搜索空间与全局搜索空间。
        // 
        // @return bool 是否成功
        inline bool Refresh() {
            return Call(mn::api_code::SearchRefresh);
        }

        // 添加搜索结果
        // API 返回后即可释放传入的数据，SDK 内部自动copy数据。
        // 
        // [i] 仅在搜索页面处于打开状态时生效。
        // [i] 仅支持当前插件所属的独立搜索空间与全局搜索空间。
        // 
        // @param item 搜索结果信息
        // @return bool
        inline bool PushResult(const mn::search::ITEM& item) {
            return Call(
                mn::api_code::SearchResultPush,
                const_cast<mn::search::ITEM*>(&item)
                );
        }
        inline bool PushResult(const mn::search::ITEM* item) {
            return Call(
                mn::api_code::SearchResultPush,
                const_cast<mn::search::ITEM*>(item)
            );
        }

        // 批量添加搜索结果
        // API 返回后即可释放传入的数据，SDK 内部自动copy数据。
        // 
        // [i] 仅在搜索页面处于打开状态时生效。
        // [i] 仅支持当前插件所属的独立搜索空间与全局搜索空间。
        // 
        // @param items 搜索结果数组
        // @param count 搜索结果数量
        // @return bool
        inline bool PushResultArray(mn::search::ITEM* items, unsigned int count) {
            return Call(
                mn::api_code::SearchResultPushAry,
                items,
                toPtr(count)
            );
        }
        inline bool PushResultArray(const std::vector<mn::search::ITEM>& items) {
            return Call(
                mn::api_code::SearchResultPushAry,
                const_cast<mn::search::ITEM*>(items.data()),
                toPtr(items.size())
            );
        }

        // 更新搜索结果
        // 此 API 采用全量更新方式，新数据将完整覆盖原有 mn::search::ITEM，包括 sid。
        // API 返回后即可释放传入的数据，SDK 内部自动copy数据。
        // 
        // [i] 仅在搜索页面处于打开状态时生效。
        // [i] 仅支持当前插件所属的独立搜索空间与全局搜索空间。
        // 
        // @param sid   搜索结果Id，更新所有 sid 等于指定值的item
        // @param item  新的搜索结果项数据（全量覆盖，包括sid）
        // @return bool
        inline bool UpdateResult(const char* sid, const mn::search::ITEM& item) {
            return Call(mn::api_code::SearchResultUpdate, toPtr(sid), const_cast<mn::search::ITEM*>(&item));
        }
        inline bool UpdateResult(const char* sid, const mn::search::ITEM* item) {
            return Call(mn::api_code::SearchResultUpdate, toPtr(sid), const_cast<mn::search::ITEM*>(item));
        }

        // 删除搜索结果
        // 
        // [i] 仅在搜索页面处于打开状态时生效。
        // [i] 仅支持当前插件所属的独立搜索空间与全局搜索空间。
        // 
        // @param sid 搜索结果Id，删除所有 sid 等于指定值的搜索结果
        // @return bool
        inline bool RemoveResult(const char* sid) {
            return Call(mn::api_code::SearchResultRemove, toPtr(sid));
        }

        // 删除搜索结果，根据sid前缀
        // 
        // [i] 仅在搜索页面处于打开状态时生效。
        // [i] 仅支持当前插件所属的独立搜索空间与全局搜索空间。
        // 
        // @param sidPrefix sid 前缀，删除所有 sid 以指定字符串开头的搜索结果
        // @return bool
        inline bool RemoveResultBySidPrefix(const char* sidPrefix) {
            return Call(mn::api_code::SearchResultRemoveBySidPrefix, toPtr(sidPrefix));
        }

        // 清空搜索结果
        // 
        // [i] 仅在搜索页面处于打开状态时生效。
        // [i] 仅支持当前插件所属的独立搜索空间与全局搜索空间。
        // 
        // @return bool
        inline bool ClearResult() {
            return Call(mn::api_code::SearchResultClear);
        }

        // 搜索结果排序
        // 关键词变更时，MayeNano会自动执行排序，无需主动调用，仅用于异步更新或添加搜索结果后，主动触发重新排序。
        // 
        // [i] 仅在搜索页面处于打开状态时生效。
        // [i] 仅支持当前插件所属的独立搜索空间与全局搜索空间。
        // 
        // @return bool
        inline bool SortResult() {
            return Call(mn::api_code::SearchResultSort);
        }


        // 获取当前搜索结果数量
        // 
        // @return 当前实际展示的搜索结果数量
        inline unsigned int GetResultCount() {
            return toUInt(Call(mn::api_code::SearchGetResultCount));
        }


        // 滚动到当前选中项，使当前选中项显示在可视区域内
        inline void ScrollToSelected() {
            Call(mn::api_code::SearchScrollToSelected);
        }

        // 选中指定搜索结果，根据索引
        // 
        // @param idx 搜索结果在列表中的索引，从 0 开始 (第一项为 0，第二项为 1，以此类推)
        inline void SelectedByIdx(long idx) {
            Call(mn::api_code::SearchResultSelectedByIdx, toPtr(idx));
        }

        // 选中指定搜索结果，根据sid
        //
        // @param sid 搜索结果Id (mn::search::ITEM.sid)
        inline void SelectedBySid(const char* sid) {
            Call(mn::api_code::SearchResultSelectedBySid, toPtr(sid));
        }

        // 获取当前选中搜索结果索引
        inline long GetSelectedIdx() {
            return mn::toLong(Call(mn::api_code::SearchGetResultSelectedIdx));
        }

        // 获取当前选中搜索结果sid
        inline std::string GetSelectedSid() {
            return api::GetApiStringAuto(mn::api_code::SearchGetResultSelectedSid);
        }


        // 计算搜索匹配权重
        // 根据关键词与目标字符串的匹配程度计算权重得分，匹配程度越高，得分越高，
        // 如需累加多个维度的匹配得分，应适当降低 maxScore，以避免总分超过预期范围。
        // 字符串指针需确保函数返回前有效
        // 
        // [!] keyword 与 target 必须使用相同的字符串编码，两个字符串指针及其指向的数据必须在函数返回前保持有效。
        // 
        // @param keyword   关键词
        // @param target    待匹配的目标字符串
        // @param maxScore  最高得分，默认为1000
        // 
        // @return 计算得到的分数，范围从0到maxScore
        inline unsigned int CalcBoost(const char* keyword, const char* target, unsigned int maxScore = 1000) {
            return toUInt(Call(mn::api_code::SearchCalcBoost, toPtr(keyword), toPtr(target), toPtr(maxScore)));
        }

        // 获取 搜索列表Id
        // @return 搜索列表Id，用于标识当前搜索列表。每次发起新一轮搜索时递增，同一轮搜索触发的所有回调与API共享此 ID，MayeNano 运行期间全局递增。返回值永远不为0
        inline unsigned int GetListId() {
            return toUInt(Call(mn::api_code::SearchGetListId));
        }


        // 当前是否为独立搜索空间
        // @return 当前处于独立搜索空间返回 true，否则返回 false。
        inline bool IsIndependent() {
            return toBool(Call(mn::api_code::SearchIsIndependent));
        }

        // 当前独立搜索空间是否属于自身插件
        // @return 属于自身插件返回 true，否则返回 false。
        inline bool IsCurrentExpandOwned() {
            return toBool(Call(mn::api_code::SearchIsCurrentExpandOwned));
        }

        // 获取当前搜索扩展项Id (eid)
        // @return 成功返回对应eid，如果当前处于非自身插件所属的独立搜索空间则返回0
        inline unsigned int GetCurrentExpandId() {
            return toUInt(Call(mn::api_code::SearchGetCurrentExpandId));
        }

        



        
        

    }


    // 分类
    namespace cate {

        // 分类操作通用回调
        // 
        // bool _MN_Cate_Operation_(unsigned int idCate);
        // 
        // @param idCate 分类ID
        // @return 是否允许执行，true 表示允许，false 表示禁止，可否拦截根据事件而定
        using PFN_OPERATION = bool (*)(unsigned int idCate);


        // CATE
        struct CATE {
            unsigned int    id      = Null; //     ID     (不支持Add函数)

            unsigned int	order   = Null; //     排序   (不支持Add函数)
            unsigned int    flags   = Null; //     此项请保持为 Null，后续可能会开放

            const char*     name    = Null; //  u8 名称

            // 视图
            struct {
                unsigned short list = Null;	// 列表类型，val: 0=使用全局设置; 1=图标; 2=列表; 3=平铺(多列);
                unsigned short size = Null;	// 尺寸，val: 0=使用全局设置; 1=中等; 2=小图标; 3=大图标;
                unsigned short name = Null;	// 名称显示(仅限图标)，val: 0=使用全局设置; 1=一行; 2=不显示名称; 3=两行; 4=三行;
            } view;

            // 排序方式 (不支持Add函数)
            struct {
                unsigned short  type = Null;    // 排序类型，val: 0=自由(默认); 1=名称; 2=类型; 3=打开次数; 4=创建时间; 5=上次运行时间; 6=上次编辑时间;
                bool            desc = false;   // 是否为降序，false=升序，true=降序
            } sort;

        };
        
        // UPDATE_TYPE
        enum UPDATE_TYPE : unsigned int {
            Order       = 1 << 4,   //    排序
            Flags       = 1 << 5,   //

            Name        = 1 << 6,   // u8 名称

            View_List   = 1 << 10,   //    视图，列表类型，val: 0=使用全局设置; 1=图标; 2=列表; 3=平铺(多列);
            View_Size   = 1 << 11,   //    视图，尺寸，val: 0=使用全局设置; 1=中等; 2=小图标; 3=大图标;
            View_Name   = 1 << 12,   //    视图，名称显示(仅限图标)，val: 0=使用全局设置; 1=一行; 2=不显示名称; 3=两行; 4=三行;

            Sort_Type   = 1 << 15,   //    排序类型，val: 0=自由(默认); 1=名称; 2=类型; 3=打开次数; 4=创建时间; 5=上次运行时间; 6=上次编辑时间;
            Sort_Desc   = 1 << 16,   //    是否为降序，false=升序，true=降序

        };

        inline mn::cate::UPDATE_TYPE operator |(mn::cate::UPDATE_TYPE a, mn::cate::UPDATE_TYPE b) {
            return static_cast<mn::cate::UPDATE_TYPE>(static_cast<unsigned int>(a) | static_cast<unsigned int>(b));
        }



        // 添加分类
        // 
        // <非线程安全>
        // 
        // @param cate 分类信息
        // @return unsigned int 成功返回 分类ID，失败返回 0
        inline unsigned int Add(const mn::cate::CATE& cate) {
            return toUInt(Call(mn::api_code::AddCate, const_cast<mn::cate::CATE*>(&cate)));
        }
        inline unsigned int Add(const mn::cate::CATE* cate) {
            return toUInt(Call(mn::api_code::AddCate, const_cast<mn::cate::CATE*>(cate)));
        }

        // 删除分类 (删除分类，同时删除其下的所有项目)
        // 
        // <非线程安全>
        // 
        // @param idCate 分类ID
        // @return bool
        inline bool Remove(unsigned int idCate) {
            return Call(mn::api_code::RemoveCate, toPtr(idCate));
        }

        // 更新分类
        // 
        // <非线程安全>
        // 
        // @param idCate 分类ID
        // @param type   更新类型，具体类型定义请参考 mn::cate::UPDATE_TYPE (支持多个更新项通过按位或运算符 | 组合)
        // @param value  待更新的数据，仅更新 type 指定的内容，不会整体替换分类数据
        // @return bool
        inline bool Update(unsigned int idCate, mn::cate::UPDATE_TYPE type, const mn::cate::CATE& value) {
            return Call(mn::api_code::UpdateCate, toPtr(idCate), reinterpret_cast<void*>(static_cast<uintptr_t>(type)), const_cast<mn::cate::CATE*>(&value));
        }
        inline bool Update(unsigned int idCate, mn::cate::UPDATE_TYPE type, const mn::cate::CATE* value) {
            return Call(mn::api_code::UpdateCate, toPtr(idCate), reinterpret_cast<void*>(static_cast<uintptr_t>(type)), const_cast<mn::cate::CATE*>(value));
        }
        

        // 指定分类是否存在
        // 
        // <非线程安全>
        // 
        // @param idCate 分类ID
        inline bool Exists(unsigned int idCate) {
            return Call(mn::api_code::ExistsCate, toPtr(idCate));
        }

        // 获取分类
        // 
        // <非线程安全>
        // 
        // @param idCate 分类ID
        // @return mn::cate::CATE* 成功返回 指向 mn::cate::CATE 的指针，失败返回 Null。
        //                         返回对象及其内部字符串均由 MayeNano 分配分配并持有，不得修改或单独释放内部成员，使用完毕后必须调用 mn::cate::Free 释放释放整个对象。
        inline mn::cate::CATE* Get(unsigned int idCate) {
            return (mn::cate::CATE*)Call(mn::api_code::GetCate, toPtr(idCate));
        }

        // 释放通过 mn::cate::Get 获取的分类数据
        // 
        // @param ptr 由 mn::cate::Get 返回的分类数据指针
        inline void Free(mn::cate::CATE* ptr) {
            Call(mn::api_code::FreeCate, ptr);
        }


        // 获取分类列表
        // 
        // <非线程安全>
        // 
        // @param data  [out] 分类 ID 数组的指针，内存由 API 分配，必须使用 mn::api::MemFree 释放
        // @param count [out] 分类数量
        // @return true 成功分配内存并写入数据(即使count为0也会返回true)，false 失败
        inline bool GetList(unsigned int** data, unsigned int* count) {
            return Call(mn::api_code::GetCateList, data, count);
        }
        inline std::vector<unsigned int> GetList() {

            std::vector<unsigned int> idList;
            unsigned int* data = Null;
            unsigned int  count = Null;

            if (Call(mn::api_code::GetCateList, &data, &count)) {
                if (data) {
                    for (unsigned int i = 0; i < count; ++i) {
                        idList.push_back(data[i]);
                    }
                    mn::api::MemFree(data);
                    return idList;
                }
            }

            return {};

        }


        // 获取当前分类ID
        // 
        // <非线程安全>
        // 
        // @return unsigned int 成功返回 当前分类ID，失败返回 0
        inline unsigned int GetCurId() {
            return toUInt(Call(mn::api_code::GetCurCateId));
        }


    }


    // 项目
    namespace item {

        // 项目操作通用回调
        // 
        // bool _MN_Item_Operation_(unsigned int idCate, unsigned int idFolder, unsigned int idItem);
        // 
        // @param idCate    分类ID
        // @param idFolder  虚拟目录ID，0 表示根目录
        // @param idItem    项目ID
        // @return 是否允许执行，true 表示允许，false 表示禁止，可否拦截根据事件而定
        using PFN_OPERATION = bool (*)(unsigned int idCate, unsigned int idFolder, unsigned int idItem);

        // 项目转移回调
        // 根据订阅的事件类型执行对应操作（移动或复制）。
        // 
        // bool _MN_Item_Copy(unsigned int idCateNew, unsigned int idFolderNew, unsigned int idCateOld, unsigned int idFolderOld, unsigned int idItem);
        // bool _MN_Item_Move(unsigned int idCateNew, unsigned int idFolderNew, unsigned int idCateOld, unsigned int idFolderOld, unsigned int idItem);
        // 
        // @param idCateNew     目标分类ID
        // @param idFolderNew   目标虚拟目录ID，0 表示根目录
        // @param idCateOld     源分类ID
        // @param idFolderOld   源虚拟目录ID，0 表示根目录
        // @param idItem        项目ID
        // @return 是否允许移动，true 表示允许，false 表示禁止
        using PFN_TRANSFER = bool (*)(unsigned int idCateNew, unsigned int idFolderNew, unsigned int idCateOld, unsigned int idFolderOld, unsigned int idItem);


        // Item Flags
        enum FLAGS : unsigned int {
            None = 0,
            RunType_Admin = 1 << 1,		// 以管理员权限运行
            RunType_Mini = 1 << 2,		// ..
            RunType_Free = 1 << 3,		// ..
            RunType_Hide = 1 << 4,		// ..

            Priority_1 = 1 << 6,		// 进程优先级-高于正常
            Priority_2 = 1 << 7,		// 进程优先级-高
            Priority_3 = 1 << 8,		// 进程优先级-实时
            Priority_4 = 1 << 9,		// 进程优先级-低于正常
            Priority_5 = 1 << 10,		// 进程优先级-低

            KeyInput = 1 << 12,		    // 热键是否为输入模式
            MouseGesture = 1 << 13,	    // 热键是否为鼠标手势模式

            KeyRange_0 = 1 << 15,		// 热键生效范围-全局应用
            KeyRange_1 = 1 << 16,		// 热键生效范围-顶级窗口标题
            KeyRange_2 = 1 << 17,		// 热键生效范围-父窗口标题
            KeyRange_3 = 1 << 18,		// 热键生效范围-窗口标题
            KeyRange_4 = 1 << 19,		// 热键生效范围-顶级窗口类名
            KeyRange_5 = 1 << 20,		// 热键生效范围-父窗口类名
            KeyRange_6 = 1 << 21,		// 热键生效范围-窗口类名
            KeyRange_7 = 1 << 22,		// 热键生效范围-文件名
            KeyRange_8 = 1 << 23,		// 热键生效范围-路径

            TypeNull = 1 << 25,		    // 类型-空白(用于占位的)
            TypeTitle = 1 << 26,		// 类型-小标题(子分类)
            TypeScript = 1 << 27,		// 类型-脚本，脚本数据储存到 Item->uri
            TypeUrl = 1 << 28,		    // 类型-URL
            TypeAppx = 1 << 29,		    // 类型-Appx
            TypeFolder = 1 << 30,		// 类型-文件夹(虚拟目录)

        };

        // Item
        struct ITEM {
            unsigned int	idCate      = Null; // 分类ID
            unsigned int    idParent    = Null; // 父级ID(用于虚拟目录，值对应项目ID，顶级为0)
            unsigned int	id          = Null; // ID             (不支持Add函数)

            unsigned int	flags       = Null; // ITEM_FLAGS

            unsigned int	order       = Null; // 排序           (不支持Add函数)
            unsigned int	runCount    = Null; // 启动次数       (不支持Add函数)

            unsigned int    colName     = Null; // 名称颜色RGBA   (不支持Add函数)

            const char* key         = Null; //  u8 热键
            const char* keyRange    = Null; //  u8 热键生效范围

            const char* name    = Null;     //  u8 名称
            const char* uri     = Null;     //  u8 位置/链接，也可能是"脚本数据"通过 FLAGS::TypeScript 判断。
            const char* param   = Null;     //  u8 启动参数
            const char* dir     = Null;     //  u8 运行目录
            const char* t       = Null;     //  u8 备注
            const char* icon    = Null;     //  u8 图标
            const char* kw      = Null;     //  u8 搜索关键词

        };
        
        // UPDATE_TYPE
        enum UPDATE_TYPE : unsigned int {
            IdCate      = 1 << 5,   //    分类ID
            IdParent    = 1 << 6,   //    父级ID(用于虚拟目录，值对应项目ID，顶级为0)

            Flags       = 1 << 8,   //    ITEM_FLAGS

            Order       = 1 << 10,   //    排序
            RunCount    = 1 << 11,   //    启动次数

            ColName     = 1 << 13,   //    名称颜色RGBA

            Key         = 1 << 15,   // u8 热键
            KeyRange    = 1 << 16,   // u8 热键生效范围

            Name        = 1 << 20,   // u8 名称
            Uri         = 1 << 21,   // u8 位置/链接，也可能是"脚本数据"通过 FLAGS::TypeScript 判断。
            Param       = 1 << 22,   // u8 启动参数
            Dir         = 1 << 23,   // u8 运行目录
            T           = 1 << 24,   // u8 备注
            Icon        = 1 << 25,   // u8 图标
            Kw          = 1 << 26,   // u8 搜索关键词
        };

        inline mn::item::UPDATE_TYPE operator |(mn::item::UPDATE_TYPE a, mn::item::UPDATE_TYPE b) {
            return static_cast<mn::item::UPDATE_TYPE>(static_cast<unsigned int>(a) | static_cast<unsigned int>(b));
        }



        // 添加项目
        // 
        // <非线程安全>
        // 
        // @param item 项目信息
        // @return unsigned int 成功返回 项目ID，失败返回 0
        inline unsigned int Add(const mn::item::ITEM& item) {
            return toUInt(Call(mn::api_code::AddItem, const_cast<mn::item::ITEM*>(&item)));
        }
        inline unsigned int Add(const mn::item::ITEM* item) {
            return toUInt(Call(mn::api_code::AddItem, const_cast<mn::item::ITEM*>(item)));
        }


        // 删除项目 (如果是虚拟目录，则删除虚拟目录与虚拟目录下的所有子项)
        // 
        // <非线程安全>
        // 
        // @param idItem 项目ID
        // @return bool
        inline bool Remove(unsigned int idItem) {
            return Call(mn::api_code::RemoveItem, toPtr(idItem));
        }

        // 更新项目
        // 
        // <非线程安全>
        // 
        // @param idItem 项目ID
        // @param type   更新类型，具体类型定义请参考 mn::item::UPDATE_TYPE (支持多个更新项通过按位或运算符 | 组合)
        // @param value  待更新的数据，仅更新 type 指定的内容，不会整体替换项目数据
        // @return bool
        inline bool Update(unsigned int idItem, mn::item::UPDATE_TYPE type, const mn::item::ITEM& value) {
            return Call(mn::api_code::UpdateItem, toPtr(idItem), reinterpret_cast<void*>(static_cast<uintptr_t>(type)), const_cast<mn::item::ITEM*>(&value));
        }
        inline bool Update(unsigned int idItem, mn::item::UPDATE_TYPE type, const mn::item::ITEM* value) {
            return Call(mn::api_code::UpdateItem, toPtr(idItem), reinterpret_cast<void*>(static_cast<uintptr_t>(type)), const_cast<mn::item::ITEM*>(value));
        }


        // 指定项目是否存在
        // 
        // <非线程安全>
        // 
        // @param idItem 项目ID
        inline bool Exists(unsigned int idItem) {
            return Call(mn::api_code::ExistsItem, toPtr(idItem));
        }

        // 获取项目
        // 
        // <非线程安全>
        // 
        // @param idItem 项目ID
        // @return  mn::item::ITEM* 成功返回 指向  mn::item::ITEM 的指针，失败返回 Null。
        //                          返回对象及其内部字符串均由 MayeNano 分配分配并持有，不得修改或单独释放内部成员，使用完毕后必须调用 mn::item::Free 释放释放整个对象。
        inline mn::item::ITEM* Get(unsigned int idItem) {
            return (mn::item::ITEM*)Call(mn::api_code::GetItem, toPtr(idItem));
        }
        
        // 释放通过 mn::item::Get 获取的项目数据
        // 
        // @param ptr 由 mn::item::Get 返回的项目数据指针
        inline void Free(mn::item::ITEM* ptr) {
            Call(mn::api_code::FreeItem, ptr);
        }


        // 获取项目列表
        // 
        // 筛选规则:
        //          idCate != 0 && idFolder != 0 : 匹配指定分类和虚拟目录
        //          idCate != 0 && idFolder == 0 : 匹配指定分类下的根目录项目
        //          idCate == 0 && idFolder != 0 : 匹配指定虚拟目录下的项目
        //          idCate == 0 && idFolder == 0 : 暂不支持
        // 
        // <非线程安全>
        // 
        // @param idCate    [in]  筛选条件，分类 ID
        // @param idFolder  [in]  筛选条件，虚拟目录 ID，0 表示根目录
        // @param data      [out] 项目 ID 数组的指针，内存由 API 分配，必须使用 mn::api::MemFree 释放
        // @param count     [out] 项目数量
        // 
        // @return true 成功分配内存并写入数据(即使count为0也会返回true)，false 失败
        inline bool GetList(unsigned int idCate, unsigned int idFolder, unsigned int** data, unsigned int* count) {
            return Call(mn::api_code::GetItemList, toPtr(idCate), toPtr(idFolder), data, count);
        }
        inline std::vector<unsigned int> GetList(unsigned int idCate, unsigned int idFolder) {

            std::vector<unsigned int> idList;
            unsigned int* data = Null;
            unsigned int  count = Null;

            if (Call(mn::api_code::GetItemList, toPtr(idCate), toPtr(idFolder), &data, &count)) {
                if (data) {
                    for (unsigned int i = 0; i < count; ++i) {
                        idList.push_back(data[i]);
                    }
                    mn::api::MemFree(data);
                    return idList;
                }
            }

            return {};

        }



        // 获取当前虚拟目录ID
        // 
        // <非线程安全>
        // 
        // @return unsigned int 成功返回 当前虚拟目录ID(ITEM.idParent)，失败返回 0，未打开虚拟目录也会返回 0
        inline unsigned int GetCurVirtualFolderId() {
            return toUInt(Call(mn::api_code::GetCurVirtualFolderId));
        }


        // 运行项目
        // 
        // <非线程安全>
        // 
        // @param idItem 项目ID
        // @return bool
        inline bool Run(unsigned int idItem) {
            return Call(mn::api_code::RunItem, toPtr(idItem));
        }





    }


    // 插件
    namespace plugin {

        // 请求结果
        struct REQUEST_RESULT {
            bool    success = false;    // 请求是否成功
            void*   value   = Null;     // 目标插件返回的数据
        };

        // 请求 ID
        using REQUEST_ID = unsigned long long;

        // 异步请求完成回调
        // @param result    请求执行结果
        // @param userData  用户自定义数据
        using PFN_REQUEST_CALLBACK = void (*)(mn::plugin::REQUEST_ID requestId, const mn::plugin::REQUEST_RESULT* result, void* userData);


        // 插件间请求回调函数
        // 
        // [!] MayeNano 不保证回调不会重入，插件必须自行处理重入安全问题。
        // [!] MayeNano 仅负责参数及返回值的传递，不负责其内存分配、释放及生命周期管理。参数与返回值的内存管理由插件双方自行约定。
        // 
        // void* _MN_PluginRequest(const char* callerPluginId, unsigned int method, void* param1, void* param2);
        // 
        // @param callerPluginId   u8 对端插件 ID (区分大小写)
        //                                  请求方：目标插件 ID
        //                                  响应方：请求来源插件 ID
        // @param method              请求方法标识
        // @param param1              请求参数 1
        // @param param2              请求参数 2
        // @return void*  请求结果，由响应方定义，内存管理遵循插件间数据传递约定。
        using PFN_REQUEST = void* (*)(const char* callerPluginId, unsigned int method, void* param1, void* param2);


        // 获取自身ID
        // 
        // @return std::string 如:"mn.cc.arae.hash"
        inline std::string GetSelfId() {
            return api::GetApiStringAuto(mn::api_code::PluginGetSelfId);
        }

        // 获取自身目录
        // 
        // @return std::string 如:".\plugin\mn.cc.arae.hash\"
        inline std::string GetSelfDir() {
            return api::GetApiStringAuto(mn::api_code::PluginGetSelfDir);
        }


        // 打开插件的设置页面
        // 主动打开或切换至指定插件的设置页面
        // 
        // [i] 目标插件必须处于启用且已加载状态。
        // [i] 目标插件必须已订阅 Plugin_SettingsPageRender 事件，否则无法打开。
        // [i] 传入 Null 或空字符串时，默认打开当前插件自身的设置页面。
        //
        // @param pluginId   u8 插件 ID (区分大小写)，Null 或空字符串表示当前插件。
        // @return bool 是否成功
        inline bool OpenSettingPage(const char* pluginId = Null) {
            return mn::toBool(Call(mn::api_code::PluginOpenSettingPage, mn::toPtr(pluginId)));
        }


        // 指定插件是否已加载
        //
        // <非线程安全>
        //
        // @param targetPluginId   u8 目标插件 ID (区分大小写)
        // @return bool
        inline bool IsLoaded(const char* targetPluginId) {
            return Call(mn::api_code::PluginIsLoaded, toPtr(targetPluginId));
        }

        // 指定插件是否已启用
        //
        // <非线程安全>
        //
        // @param targetPluginId   u8 目标插件 ID (区分大小写)
        // @return bool
        inline bool IsEnabled(const char* targetPluginId) {
            return Call(mn::api_code::PluginIsEnabled, toPtr(targetPluginId));
        }

        // 指定插件是否存在且可调用(已启用且已加载)
        //
        // <非线程安全>
        //
        // @param targetPluginId   u8 目标插件 ID (区分大小写)
        // @return bool
        inline bool IsAvailable(const char* targetPluginId) {
            return Call(mn::api_code::PluginIsAvailable, toPtr(targetPluginId));
        }

        

        
        // 获取指定插件的基本信息
        //
        // <非线程安全>
        //
        // @param targetPluginId   u8 目标插件 ID (区分大小写)
        // @return mn::PLUGIN_INFO* 成功返回 指向  mn::PLUGIN_INFO 的指针(Api仅填充基本信息)，失败返回 Null。
        //                          返回对象及其内部字符串均由 MayeNano 分配分配并持有，不得修改或单独释放内部成员，使用完毕后必须调用 mn::plugin::FreeInfo 释放释放整个对象。
        inline mn::PLUGIN_INFO* GetInfo(const char* targetPluginId) {
            return static_cast<mn::PLUGIN_INFO*>( Call(mn::api_code::PluginGetInfo, toPtr(targetPluginId)) );
        }

        // 释放通过 mn::plugin::GetInfo 获取的插件基本信息数据
        // 
        // @param ptr 由 mn::plugin::GetInfo 返回的插件基本信息指针
        inline void FreeInfo(mn::PLUGIN_INFO* ptr) {
            Call(mn::api_code::PluginFreeInfo, ptr);
        }

        // 获取已加载插件列表
        //
        // <非线程安全>
        //
        // @return std::vector <std::string> 已加载插件的 ID 列表
        inline std::vector <std::string> GetPluginList() {

            void* ptr = Call(mn::api_code::PluginGetPluginList);
            char* data = static_cast<char*>(ptr);
            
            if (!data) return {};

            std::vector <std::string> r;

            while (data && *data != '\0') {
                std::string_view id(data);
                r.emplace_back(id);
                data += id.size() + 1;
            }

            // 释放
            Call(mn::api_code::PluginGetPluginList, ptr);

            return r;

        }
        




        // 向指定插件发送请求
        // MayeNano自动检查目标插件是否已启用及加载，未启用或未加载时请求失败(返回 Null)
        // 当 targetPluginId 为 Null 或空字符串时，自动将请求目标重定向为当前插件自身。
        // 
        // <非线程安全>
        //
        // @param targetPluginId   u8 目标插件 ID (区分大小写)；为 Null 或空字符串时指向自身
        // @param method              请求方法标识，由目标插件定义
        // @param param1              请求参数 1
        // @param param2              请求参数 2
        // @return void*  目标插件返回的数据，调用失败返回 Null
        inline mn::plugin::REQUEST_RESULT Request(const char* targetPluginId, unsigned int method = Null, void* param1 = Null, void* param2 = Null) {
            REQUEST_RESULT result{};
            Call(mn::api_code::PluginRequest, &result, toPtr(targetPluginId), toPtr(method), param1, param2);
            return result;
        }


        // 向指定插件发送异步请求
        // MayeNano自动检查目标插件是否已启用及加载，未启用或未加载时请求失败
        // 当 targetPluginId 为 Null 或空字符串时，自动将请求目标重定向为当前插件自身。
        // 请求提交成功后，通过 callback 接收最终执行结果。
        //
        // [i] 目标插件的请求处理事件(Plugin_Request)及 callback 均在主线程执行。
        // [i] 请求提交成功后，返回的 REQUEST_ID 可用于等待或取消请求。
        //
        // @param targetPluginId  u8 目标插件 ID (区分大小写)；为 Null 或空字符串时指向自身
        // @param method             请求方法标识，由目标插件定义
        // @param param1             请求参数 1
        // @param param2             请求参数 2
        // @param callback           请求完成回调，允许为 Null
        // @param userData           用户自定义数据，原样传递给 callback
        // @return REQUEST_ID 成功返回 异步请求ID ,失败返回0
        inline mn::plugin::REQUEST_ID RequestAsync(const char* targetPluginId, unsigned int method, void* param1, void* param2, mn::plugin::PFN_REQUEST_CALLBACK callback = Null, void* userData = Null) {
            return toULongLong(
                Call(mn::api_code::PluginRequestAsync, toPtr(targetPluginId), toPtr(method), param1, param2, reinterpret_cast<void*>(callback), userData)
            );
        }

        // 向指定插件发送异步请求，并等待获取请求结果
        // MayeNano自动检查目标插件是否已启用及加载，未启用或未加载时请求失败
        // 当 targetPluginId 为 Null 或空字符串时，自动将请求目标重定向为当前插件自身。
        // 
        // [i] 目标插件的请求处理事件(Plugin_Request)及 callback 均在主线程执行。
        // [i] 通过返回值 success 判断请求是否成功
        // [i] 请求完成后，结果在 MayeNano 内部保留10s
        // 
        // @param targetPluginId  u8 目标插件 ID (区分大小写)；为 Null 或空字符串时指向自身
        // @param method             请求方法标识，由目标插件定义
        // @param param1             请求参数 1
        // @param param2             请求参数 2
        // @param timeout            最大等待时间（毫秒），Null 表示无限等待
        // @return mn::plugin::REQUEST_RESULT
        inline mn::plugin::REQUEST_RESULT RequestAsyncAuto(const char* targetPluginId, unsigned int method, void* param1, void* param2, unsigned int timeout = 5000) {
            auto requestId = toULongLong(Call(mn::api_code::PluginRequestAsync, toPtr(targetPluginId), toPtr(method), param1, param2));
            if (
                requestId &&
                Call(mn::api_code::PluginRequestAsyncWait, mn::toPtr(requestId), mn::toPtr(timeout))
                ) {
                mn::plugin::REQUEST_RESULT result{};
                Call(mn::api_code::PluginRequestAsyncGetResult, mn::toPtr(requestId), &result);
                return result;
            }
            return {};
        }


        // 等待异步请求完成
        // 等待指定请求执行结束或达到超时时间。
        // 
        // [!] 此 API 不允许在主线程调用。
        //
        // @param requestId  异步请求ID
        // @param timeout    最大等待时间（毫秒），Null 表示无限等待
        // @return bool true 表示请求已完成，false 表示请求不存在、等待超时或等待失败
        inline bool RequestAsyncWait(mn::plugin::REQUEST_ID requestId, unsigned int timeout = Null) {
            return toBool(
                Call(mn::api_code::PluginRequestAsyncWait, mn::toPtr(requestId), mn::toPtr(timeout))
            );
        }

        // 获取异步请求返回值
        // 
        // [i] 通过返回值 success 判断请求是否成功
        // [i] 请求完成后，结果在 MayeNano 内部保留10s
        //
        // @param requestId  异步请求ID
        // @return mn::plugin::REQUEST_RESULT
        inline mn::plugin::REQUEST_RESULT RequestAsyncGetResult(mn::plugin::REQUEST_ID requestId) {
            mn::plugin::REQUEST_RESULT result{};
            Call(mn::api_code::PluginRequestAsyncGetResult, mn::toPtr(requestId), &result);
            return result;
        }

        // 取消异步请求
        // 
        // [i] 仅能取消尚未开始执行的请求，无法中断正在执行的请求。
        // 
        // @param requestId  异步请求ID
        // @return bool 取消成功返回 true；异步请求不存在、已开始执行或取消失败返回 false。
        inline bool RequestAsyncCancel(mn::plugin::REQUEST_ID requestId) {
            return toBool(
                Call(mn::api_code::PluginRequestAsyncCancel, mn::toPtr(requestId))
            );
        }




    }


    // System
    namespace system {

        // 写配置项
        // 
        // 保存到当前插件目录，与其他插件的配置相互独立。
        // 
        // @param key 配置项名称
        // @param val 配置项值
        // @return bool
        inline bool SetCfgItem(const char* key, const char* val) {
            return Call(mn::api_code::SetCfgItem, toPtr(key), toPtr(val));
        }

        // 读配置项
        // 
        // 从当前插件的配置文件中读取指定配置项。
        // 
        // @param key       配置项名称
        // @param defVal    配置项不存在时使用的默认值，默认为空字符串
        // @param bufSize   读取缓冲区大小，默认为 200 字节
        // @return std::string
        inline std::string GetCfgItem(const char* key, const char* defVal = Null, size_t bufSize = 200) {
            std::string buf(bufSize, '\0');
            size_t ws = (size_t)Call(mn::api_code::GetCfgItem, toPtr(key), toPtr(defVal), buf.data(), toPtr(buf.size()));
            buf.resize((std::min)((size_t)ws, buf.size()));
            return buf;
        }


        // INPUT_BOX
        // 需确保 InputBox 返回前数据有效
        struct INPUT_BOX {
            const char* title               = Null;     // 窗口标题
            const char* msg                 = Null;     // 提示信息
            const char* initialText         = Null;     // 初始文本

            int inputMode                   = 1;        // 输入方式，参数值可以为以下值： 1、输入文本； 2、输入整数； 3、输入小数(未实现)； 4、输入密码(不支持多行)。
            bool multiLineEdit              = false;    // 是否为多行编辑框

            const char* btnTextOK           = Null;     // 确认按钮标题
            const char* btnTextCancel       = Null;     // 取消按钮标题

            int msgHeight                   = 45;       // 提示标签高度
            int winWidth                    = 390;      // 窗口宽度
            
            void* parentHwnd                = Null;     // 父窗口句柄，-1表示使用主窗口句柄

            struct  {
                int left   = 10;
                int top    = 10;
                int right  = 10;
                int bottom = 10;
            } padding; // 内边距
        };
        // INPUT_BOX
        // 需确保 InputBox 返回前数据有效
        struct INPUT_BOXW {
            const wchar_t* title            = Null;     // 窗口标题
            const wchar_t* msg              = Null;     // 提示信息
            const wchar_t* initialText      = Null;     // 初始文本

            int inputMode                   = 1;        // 输入方式，参数值可以为以下值： 1、输入文本； 2、输入整数； 3、输入小数(未实现)； 4、输入密码(不支持多行)。
            bool multiLineEdit              = false;    // 是否为多行编辑框

            const wchar_t* btnTextOK        = Null;     // 确认按钮标题
            const wchar_t* btnTextCancel    = Null;     // 取消按钮标题

            int msgHeight                   = 45;       // 提示标签高度
            int winWidth                    = 390;      // 窗口宽度

            void* parentHwnd                = Null;     // 父窗口句柄，-1表示使用主窗口句柄

            struct {
                int left   = 10;
                int top    = 10;
                int right  = 10;
                int bottom = 10;
            } padding; // 内边距
        };

        // 弹出输入框
        // 
        // InputBoxA 使用 Windows 当前 ANSI 代码页。
        // InputBoxW 使用 UTF-16。
        // InputBoxU8 使用 UTF-8。
        // 
        // @param ib        [in]  输入框配置，具体字段参考 INPUT_BOX / INPUT_BOXW
        // @param buf       [out] 输入缓冲区指针
        // @param bufLen    [in]  输入缓冲区长度(所有编码均为字节数)
        // 
        // @return  true  = 点击确认; 
        //          false = 点击取消或者关闭窗口; 
        inline bool InputBoxA(INPUT_BOX* ib, char* buf, unsigned int bufLen) {
            return Call(mn::api_code::InputBoxA,
                static_cast<void*>(ib),
                static_cast<void*>(buf),
                reinterpret_cast<void*>(static_cast<uintptr_t>(bufLen))
            );
        }
        inline bool InputBoxW(INPUT_BOXW* ib, wchar_t* buf, unsigned int bufLen) {
            return Call(mn::api_code::InputBoxW,
                static_cast<void*>(ib),
                static_cast<void*>(buf),
                reinterpret_cast<void*>(static_cast<uintptr_t>(bufLen))
            );
        }
        inline bool InputBoxU8(INPUT_BOX* ib, char* buf, unsigned int bufLen) {
            return Call(mn::api_code::InputBoxU8,
                static_cast<void*>(ib),
                static_cast<void*>(buf),
                reinterpret_cast<void*>(static_cast<uintptr_t>(bufLen))
            );
        }


    }


    // UI控件
    namespace control {


        // 专用于设置页面
        // 
        // [!] 仅用于设置页面，请勿在其他位置使用
        // 
        namespace setting {

            // 控件通用参数
            struct BASE {
                unsigned int    indent      = 0;        // 缩进级别，用于控制控件的层级缩进。
                bool            isRestart   = false;    // 是否标记为重启生效
                const char*     tip         = Null;     // 提示信息(tooltip)

                const char*     name        = Null;     // 显示名称
            };

            

            // 开启新行，并设置绘制列
            // 设置页面专用组件无需调用此 API。
            // 
            // <非线程安全>
            // 
            // @param column 后续控件的绘制列索引，可选值：0=第一列; 1=第二列;
            inline void NewRow(unsigned int column = 0) {
                Call(mn::api_code::ControlSettingNewRow, mn::toPtr(column));
            }



            // 标题
            // 
            // <非线程安全>
            // 
            // @indent  缩进级别
            // @title   标题字符串
            inline void Title(unsigned int indent, const char* title) {
                Call(mn::api_code::ControlSettingTitle, mn::toPtr(indent), mn::toPtr(title));
            }


            // 输入框参数
            struct INPUT {
                unsigned int    indent      = 0;        // 缩进级别，用于控制控件的层级缩进。
                bool            isRestart   = false;    // 是否标记为重启生效
                const char*     tip         = Null;     // 提示信息(tooltip)

                const char*     name        = Null;     // 显示名称
                const char*     hint        = Null;     // 占位提示文本

                char*           buf         = Null;     // 输入内容缓冲区，用于存储和读取输入文本。
                unsigned int    bufLen      = Null;     // 输入缓冲区的容量，单位为字节，包含字符串结束符 '\0'。
            };

            // 输入框
            // 
            // <非线程安全>
            // 
            // @param input 输入框参数
            // @return bool 输入内容是否发生变化
            inline bool Input(const INPUT& input) {
                return toBool(Call(mn::api_code::ControlSettingInput, const_cast<mn::control::setting::INPUT*>(&input)));
            }


            // 复选框参数
            struct CHECKBOX {
                unsigned int    indent      = 0;        // 缩进级别，用于控制控件的层级缩进。
                bool            isRestart   = false;    // 是否标记为重启生效
                const char*     tip         = Null;     // 提示信息(tooltip)

                const char*     name        = Null;     // 显示名称

                bool*           v           = Null;     // 复选框状态指针，true 表示选中，false 表示未选中。
            };

            // 复选框
            // 
            // <非线程安全>
            // 
            // @param checkbox 复选框参数
            // @return bool 复选框状态是否发生变化
            inline bool Checkbox(const CHECKBOX& checkbox) {
                return toBool(Call(mn::api_code::ControlSettingCheckbox, const_cast<mn::control::setting::CHECKBOX*>(&checkbox)));
            }


            // 下拉选择框
            // 
            // <非线程安全>
            // 
            // @param base             控件参数
            // @param selected_index   当前选中项的索引指针，调用后可获取或更新选中索引，-1 表示未选中，索引从 0 开始。
            // @param items         u8 下拉选项列表，插件必须确保数组及其字符串数据在 API 返回前始终有效。
            // @return bool 选中项是否发生改变
            inline bool Combo(const BASE& base, int* selected_index, const std::vector<const char*>& items) {
                return toBool(Call(
                    mn::api_code::ControlSettingCombo,
                    const_cast<mn::control::setting::BASE*>(&base),
                    selected_index,
                    const_cast<void*>(static_cast<const void*>(items.data())),
                    mn::toPtr(items.size())
                ));
            }

            // 下拉选择框
            // 
            // <非线程安全>
            // 
            // @param base             控件参数
            // @param selected_index   当前选中项的索引指针，调用后可获取或更新选中索引，-1 表示未选中，索引从 0 开始。
            // @param items         u8 下拉选项列表，使用 '\0' 分隔各选项，以 "\0\0" 结尾，插件必须确保数组及其字符串数据在 API 返回前始终有效。
            // @return bool 选中项是否发生改变
            inline bool Combo(const BASE& base, int* selected_index, const char* items) {
                return toBool(Call(
                    mn::api_code::ControlSettingCombo2,
                    const_cast<mn::control::setting::BASE*>(&base),
                    selected_index,
                    mn::toPtr(items)
                ));
            }

            
            // 滑块
            struct SLIDER {
                unsigned int    indent      = 0;        // 缩进级别，用于控制控件的层级缩进。
                bool            isRestart   = false;    // 是否标记为重启生效
                const char*     tip         = Null;     // 提示信息(tooltip)

                const char*     name        = Null;     // 显示名称

                int*            current_val = Null;     // 当前值指针，调用后可获取或更新滑块值。
                int             min         = Null;     // 最小值
                int             max         = Null;     // 最大值
                const char*     format      = "%d";     // 数值显示格式
            };

            // 滑块
            // 
            // <非线程安全>
            // 
            // @param slider 滑块参数
            // @return bool 滑块是否发生变化
            inline bool Slider(const SLIDER& slider) {
                return toBool(Call(mn::api_code::ControlSettingSlider, const_cast<mn::control::setting::SLIDER*>(&slider)));
            }


        }



        // 在上一个控件后开启同一行布局。
        // 
        // <非线程安全>
        // 
        // @param offset_from_start_x 相对于窗口起始位置的 X 轴偏移量，0 表示不指定偏移。
        // @param spacing             与上一个控件之间的间距，-1 表示使用默认间距。
        inline void SameLine(int offset_from_start_x = 0, int spacing = -1) {
            Call(mn::api_code::ControlSameLine, mn::toPtr(offset_from_start_x), mn::toPtr(spacing));
        }

        // 添加指定尺寸的空白占位区域。
        // 
        // <非线程安全>
        // 
        inline void Dummy(int x, int y) {
            Call(mn::api_code::ControlDummy, mn::toPtr(x), mn::toPtr(y));
        }

        // 结束当前水平布局，或在水平布局环境中强制换行。
        // 
        // <非线程安全>
        // 
        inline void NewLine() {
            Call(mn::api_code::ControlNewLine);
        }




        // 标签
        // 
        // <非线程安全>
        // 
        inline void Text(const char* str) {
            Call(mn::api_code::ControlText, mn::toPtr(str));
        }

        // 标签 (支持自动换行)
        // 
        // <非线程安全>
        // 
        inline void TextWrap(const char* str) {
            Call(mn::api_code::ControlTextWrap, mn::toPtr(str));
        }


        // 按钮
        // 
        // <非线程安全>
        // 
        // @param label u8 显示字符串，支持 ImGui ID 语法（##、###）
        // @param cx       宽度，为 Null 则自动设置
        // @param cy       高度，为 Null 则自动设置
        // @return 按钮是否被点击。
        inline bool Button(const char* label, unsigned int cx = Null,unsigned int cy = Null) {
            return mn::toBool(Call(mn::api_code::ControlButton, mn::toPtr(label), mn::toPtr(cx), mn::toPtr(cy)));
        }


        // 输入框
        // 
        // <非线程安全>
        // 
        // @param label     标签，支持 ImGui ID 语法（##、###）
        // @param hint      占位提示文本，可以为Null
        // @param buf       内容缓冲区，用于存储和读取输入文本
        // @param bufLen    缓冲区的容量，单位为字节，包含字符串结束符 '\0'
        // @return bool 输入内容是否发生变化
        inline bool Input(const char* label, const char* hint, char* buf, unsigned int bufLen) {
            return toBool(Call(mn::api_code::ControlInput, mn::toPtr(label), mn::toPtr(hint), mn::toPtr(buf), mn::toPtr(bufLen)));
        }

        // 输入框-多行
        // 
        // <非线程安全>
        // 
        // @param label     标签，支持 ImGui ID 语法（##、###）
        // @param buf       内容缓冲区，用于存储和读取输入文本
        // @param bufLen    缓冲区的容量，单位为字节，包含字符串结束符 '\0'
        // @param cx        宽度，为 Null 则自动设置
        // @param cy        高度，为 Null 则自动设置
        // @return bool 输入内容是否发生变化
        inline bool InputMultiline(const char* label, char* buf, unsigned int bufLen, unsigned int cx = Null, unsigned int cy = Null) {
            return toBool(Call(mn::api_code::ControlInputMultiline, mn::toPtr(label), mn::toPtr(buf), mn::toPtr(bufLen), mn::toPtr(cx), mn::toPtr(cy)));
        }

        // 输入框-多行可调
        // 
        // <非线程安全>
        // 
        // @param label             标签，支持 ImGui ID 语法（##、###）
        // @param buf               内容缓冲区，用于存储和读取输入文本
        // @param bufLen            缓冲区的容量，单位为字节，包含字符串结束符 '\0'
        // @param resize_height     高度指针，用于储存用户动态调整高度，此参数必须提供有效指针
        // @param cx                宽度，为 Null 则自动设置
        // @param cy                最小高度
        // @return bool 输入内容是否发生变化
        inline bool InputMultilineResize(const char* label, char* buf, unsigned int bufLen, unsigned int* resize_height, unsigned int cx = Null, unsigned int cy = Null) {
            return toBool(Call(mn::api_code::ControlInputMultilineResize, mn::toPtr(label), mn::toPtr(buf), mn::toPtr(bufLen), static_cast<void*>(resize_height), mn::toPtr(cx), mn::toPtr(cy)));
        }


        // 复选框
        // 
        // <非线程安全>
        // 
        // @param label     标签，支持 ImGui ID 语法（##、###）
        // @param v         复选框状态指针，true 表示选中，false 表示未选中。
        // @return bool 复选框状态是否发生变化
        inline bool Checkbox(const char* label, bool* v) {
            return toBool(Call(mn::api_code::ControlCheckbox, mn::toPtr(label), static_cast<void*>(v)));
        }


        // 下拉选择框
        // 
        // <非线程安全>
        // 
        // @param label            标签，支持 ImGui ID 语法（##、###）
        // @param selected_index   当前选中项的索引指针，调用后可获取或更新选中索引，-1 表示未选中，索引从 0 开始。
        // @param items         u8 下拉选项列表，插件必须确保数组及其字符串数据在 API 返回前始终有效。
        // @return bool 选中项是否发生改变
        inline bool Combo(const char* label, int* selected_index, const std::vector<const char*>& items) {
            return toBool(Call(
                mn::api_code::ControlCombo,
                mn::toPtr(label),
                selected_index,
                const_cast<void*>(static_cast<const void*>(items.data())),
                mn::toPtr(items.size())
            ));
        }

        // 下拉选择框
        // 
        // <非线程安全>
        // 
        // @param label            标签，支持 ImGui ID 语法（##、###）
        // @param selected_index   当前选中项的索引指针，调用后可获取或更新选中索引，-1 表示未选中，索引从 0 开始。
        // @param items         u8 下拉选项列表，使用 '\0' 分隔各选项，以 "\0\0" 结尾，插件必须确保数组及其字符串数据在 API 返回前始终有效。
        // @return bool 选中项是否发生改变
        inline bool Combo(const char* label, int* selected_index, const char* items) {
            return toBool(Call(
                mn::api_code::ControlCombo2,
                mn::toPtr(label),
                selected_index,
                mn::toPtr(items)
            ));
        }





    }


    // 事件
    namespace event {

        // 通知事件
        enum class type : unsigned int {

            #pragma region 插件事件

            // 插件事件-接收其他插件调用
            // 当其他插件通过插件间调用接口向当前插件发送调用请求时触发。
            // 
            // callback = mn::plugin::PFN_REQUEST
            Plugin_Request = 1000,

            // 插件事件-所有插件加载完成
            // 当所有已启用的插件均完成加载后触发。
            //
            // 以下情况会触发此事件: 
            //      - MayeNano启动时，所有已启用的插件均完成首次加载后(PLUGIN_INFO.fnLoad)。
            //      - 用户在设置页面启用任意插件，且该插件完成加载后。
            //
            // 
            // callback = PFN_VOID
            Plugin_LoadComplete = 1100,


            // 插件事件-启用
            // 当用户在设置页面启用插件时触发。
            // 
            // 若插件此前尚未加载，将先调用 PLUGIN_INFO.fnLoad，随后触发此事件。
            // 
            // callback = PFN_VOID
            Plugin_Enable = 1201,

            // 插件事件-禁用
            // 当用户在设置页面禁用插件时触发。
            // 
            // 仅通知插件执行禁用处理，MayeNano 不会自动清理该插件已注册的事件订阅、搜索扩展项等。
            // 
            // callback = PFN_VOID
            Plugin_Disable = 1202,

            // 插件事件-打开选项
            // 当用户点击插件选项按钮时触发。
            // 
            // [i] 仅当插件已启用且已订阅此事件时，选项按钮才可用。
            // [i] 此事件仅通知插件选项按钮被点击，不会自动切换至设置页面 (Plugin_SettingsPageRender)
            // [i] 若同时订阅了 Plugin_SettingsPageRender 事件，可通过 mn::plugin::OpenSettingPage() 主动打开自身设置页面。
            // 
            // callback = PFN_VOID
            Plugin_OpenOption = 1203,

            // 插件事件-设置页面渲染
            // 当用户切换至该插件对应的设置页面 Tab 时触发，用于渲染插件设置界面。
            // 
            // [i]  仅当插件已启用且已订阅此事件时，对应的设置页面 Tab 才会显示。
            // [!!] 设置页面处于活动状态期间，每帧均会调用一次回调（约等于应用程序帧率）。
            // [i]  插件负责在回调中绘制设置页面的全部 UI 内容。
            // [!!] 回调在主线程执行，请勿执行耗时操作或阻塞当前线程。
            // [!!] 回调仅用于 UI 绘制，不应在其中执行阻塞式等待或长时间任务。
            // 
            // [i]  可通过 mn::plugin::OpenSettingPage() 主动打开自身设置页面。
            // 
            // 
            // callback = PFN_VOID
            Plugin_SettingsPageRender = 1204,


            #pragma endregion


            #pragma region 菜单事件

            // 菜单事件-菜单即将打开
            // 当上下文菜单即将打开前触发。
            //
            // [i] 可通过回调返回值决定是否允许显示 MayeNano 原生菜单。
            // [i] 此事件不支持添加菜单项，如需添加菜单项，请使用 Menu_Create 事件。
            //
            // callback = mn::menu::PFN_BEFORE_OPEN
            Menu_BeforeOpen = 2001,

            // 菜单事件-菜单创建
            // 当创建菜单项时触发。
            // 
            // callback = mn::menu::PFN_CREATE
            Menu_Create = 2002,


            #pragma endregion


            #pragma region 搜索事件
            
            // 搜索事件-搜索窗口打开后
            // 
            // callback = PFN_VOID
            Search_WinOpen = 3001,

            // 搜索事件-搜索窗口即将关闭
            // 
            // callback = PFN_VOID
            Search_WinClose = 3002,

            // 搜索事件-进入独立搜索空间
            // 当用户进入由当前插件注册的独立搜索空间时触发。
            // 
            // callback = mn::search::PFN_INDEPENDENT_SPACE
            Search_IndependentSpace_Enter = 3010,

            // 搜索事件-退出独立搜索空间
            // 当用户退出由当前插件注册的独立搜索空间时触发。
            // 搜索窗口关闭时，若当前处于独立搜索空间，则此事件会先于 "搜索窗口即将关闭" 事件触发。
            // 
            // callback = mn::search::PFN_INDEPENDENT_SPACE
            Search_IndependentSpace_Exit = 3011,

            // 搜索事件-搜索重新匹配
            // 搜索关键词变更时触发，用于重新匹配搜索结果。
            // 关键词为空或当前处于搜索扩展项的独立搜索空间时，不会触发此事件。
            // 事件触发前，MayeNano 会自动清空上一次全部搜索结果。
            // 事件在搜索结果匹配前触发，回调中填充的结果将自动参与后续匹配与排序，无需单独调用结果排序接口。
            // 
            // 建议使用 mn::search::CalcBoost 计算搜索结果的匹配权重。
            // 
            // callback = mn::search::PFN_REMATCH
            Search_Rematch = 3100,

            // 搜索事件-搜索结果选中项改变
            // 仅处于搜索扩展项的独立搜索空间时生效
            // 
            // 以下情况会触发此事件: 
            //      - 用户通过 Tab 键或方向键切换选中的搜索结果。
            //      - 搜索关键词发生变更并重新触发搜索时，默认选中第一个搜索结果。
            //      - 搜索关键词未发生变更但重新触发搜索时，默认选中第一个搜索结果。
            //      - 搜索结果增加时，如果结果列表非空，则默认选中第一个搜索结果。
            //      - 删除搜索结果时，如果被删除的是当前选中项，则自动调整选中项并触发事件。
            //      - 删除搜索结果后，如果结果列表为空，则触发事件，此时不存在选中项。
            // 
            // callback = mn::search::PFN_SELECTED_CHANGED
            Search_SelectedChanged = 3101,



            #pragma endregion


            #pragma region 分类事件

            // 分类事件-切换
            // 当用户切换当前选中分类时触发。
            // 
            // [i] 此事件仅用于通知，无法通过回调阻止或拦截。
            //
            // callback = mn::cate::PFN_OPERATION
            Cate_Changed = 5001,
            
            // 分类事件-添加
            // 当添加分类时触发。
            // 
            // [i] 此事件仅用于通知，无法通过回调阻止或拦截。
            //
            // callback = mn::cate::PFN_OPERATION
            Cate_Add = 5002,
            
            // 分类事件-删除
            // 当分类即将被删除时触发。
            // 
            // [i] 可通过回调返回值决定是否允许删除。
            //
            // callback = mn::cate::PFN_OPERATION
            Cate_Remove = 5003,
            
            // 分类事件-更新
            // 当分类信息发生变更后触发。
            // 
            // [i] 此事件仅用于通知，无法通过回调阻止或拦截。
            // [i] 不会接收由自身插件触发的更新事件
            //
            // callback = mn::cate::PFN_OPERATION
            Cate_Update = 5004,

            // 分类事件-排序
            // 当用户主动调整分类顺序时触发。
            // 
            // [i] 可通过回调返回值决定是否允许排序。
            // [i] 不会因插件调用 API 修改分类顺序而触发。
            // 
            // callback = mn::cate::PFN_OPERATION
            Cate_UserSort = 5005,


            #pragma endregion


            #pragma region 项目事件

            // 项目事件-即将运行
            // 当运行项目前触发。
            //
            // [i] 可通过回调返回值决定是否允许运行。
            // 
            // callback = mn::item::PFN_OPERATION
            Item_Run = 5501,

            // 项目事件-运行完毕
            // 当运行完毕项目后触发。
            // 
            // [i] 如果项目被拦截运行，则不会触发此事件。
            // [i] 此事件仅用于通知，无法通过回调阻止或拦截。
            // 
            // callback = mn::item::PFN_OPERATION
            Item_RunDone = 5502,

            // 项目事件-添加
            // 当添加项目时触发，在执行添加操作时调用。
            //
            // [i] 可通过回调返回值决定是否允许添加。
            // 
            // callback = mn::item::PFN_OPERATION
            Item_Add = 5503,

            // 项目事件-删除
            // 当项目即将被删除时触发。
            // 
            // [i] 可通过回调返回值决定是否允许删除。
            //
            // callback = mn::item::PFN_OPERATION
            Item_Remove = 5504,

            // 项目事件-更新
            // 当项目信息发生变更后触发。
            // 
            // [i] 此事件仅用于通知，无法通过回调阻止或拦截。
            //
            // callback = mn::item::PFN_OPERATION
            Item_Update = 5505,
            
            // 项目事件-排序
            // 当用户主动调整项目顺序时触发，在执行调整操作前调用。
            // 
            // [i] 可通过回调返回值决定是否允许排序。
            // [i] 不会因插件调用 API 修改项目顺序而触发。
            // 
            // callback = mn::item::PFN_OPERATION
            Item_UserSort = 5506,

            // 项目事件-即将移动
            // 当项目即将被移动时触发，在执行移动操作前调用。
            //
            // [i] 可通过回调返回值决定是否允许移动该项目。
            // [i] 此事件表示项目位置即将变更，而非将项目添加到剪贴板。
            // 
            // callback = mn::item::PFN_TRANSFER
            Item_Move = 5507,

            // 项目事件-即将复制
            // 当项目即将被复制时触发，在创建副本前调用。
            //
            // [i] 可通过回调返回值决定是否允许创建该项目的副本。
            // [i] 此事件表示即将创建项目副本，而非将项目添加到剪贴板。
            // 
            // callback = mn::item::PFN_TRANSFER
            Item_Copy = 5508,


            #pragma endregion


            #pragma region 主窗口事件

            // 主窗口事件-显示
            // 
            // callback = PFN_VOID
            WinMain_Show = 7001,

            // 主窗口事件-隐藏
            // 
            // callback = PFN_VOID
            WinMain_Hide = 7002,


            // 主窗口事件-获得焦点
            // 
            // callback = PFN_VOID
            WinMain_SetFocus = 7003,

            // 主窗口事件-失去焦点
            // 
            // callback = PFN_VOID
            WinMain_KillFocus = 7004,


            // 主窗口事件-位置改变
            // 
            // callback = mn::PFN_CONST_RECT
            WinMain_Move = 7005,

            // 主窗口事件-尺寸改变
            // 
            // callback = mn::PFN_CONST_RECT
            WinMain_Size = 7006,

            // 主窗口事件-位置与尺寸即将改变
            // 
            // callback = mn::PFN_CONST_RECT
            WinMain_BeginMoveSize = 7007,
            
            // 主窗口事件-位置与尺寸结束改变
            // 
            // callback = mn::PFN_CONST_RECT
            WinMain_EndMoveSize = 7008,

            #pragma endregion


        };


        #define MN_FN_SUBSCRIBE(cbType) inline bool Subscribe(mn::event::type event, cbType callback) { return Call(mn::api_code::SubscribeEvent, reinterpret_cast<void*>(static_cast<uintptr_t>(event)), reinterpret_cast<void*>(callback)); }
        
        // 订阅插件事件。
        // 
        // 根据事件类型选择对应的回调函数重载。
        // 同一事件只能订阅一次，重复订阅将失败。
        // 
        // @param event     需要订阅的事件类型
        // @param callback  事件回调函数，函数签名由事件类型决定
        // 
        // @return bool 成功返回 true，失败返回 false
        MN_FN_SUBSCRIBE(mn::PFN_VOID);
        MN_FN_SUBSCRIBE(mn::PFN_CONST_RECT);
        MN_FN_SUBSCRIBE(mn::menu::PFN_BEFORE_OPEN);
        MN_FN_SUBSCRIBE(mn::menu::PFN_CREATE);
        MN_FN_SUBSCRIBE(mn::search::PFN_REMATCH);
        MN_FN_SUBSCRIBE(mn::search::PFN_SELECTED_CHANGED);
        MN_FN_SUBSCRIBE(mn::search::PFN_INDEPENDENT_SPACE);
        MN_FN_SUBSCRIBE(mn::cate::PFN_OPERATION);
        MN_FN_SUBSCRIBE(mn::item::PFN_OPERATION);
        MN_FN_SUBSCRIBE(mn::item::PFN_TRANSFER);
        MN_FN_SUBSCRIBE(mn::plugin::PFN_REQUEST);
        
        #undef MN_FN_SUBSCRIBE

        

        // 退订指定插件事件。
        // 
        // @param event 需要取消订阅的事件类型
        // @return bool
        inline bool Unsubscribe(mn::event::type event) {
            return Call(mn::api_code::UnsubscribeEvent, reinterpret_cast<void*>(static_cast<uintptr_t>(event)));
        }


        // 退订当前插件所有已订阅的事件。
        // 
        // @return bool
        inline bool UnsubscribeAll() {
            return Call(mn::api_code::UnsubscribeAllEvent);
        }




    }

    
    
}






#endif //INCLUDE_SDK_MN_HPP
