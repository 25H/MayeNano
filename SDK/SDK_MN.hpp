/**
  * MayeNano minimum version:   7.1.x.x
  * Last modified time:         2026-11-27 16:45
  * 
  * 
  * [字符编码]
  * 所有可见字符串编码必须为 UTF-8
  * 
  * 
  * [内存与生命周期约定]
  * 所有数据均由插件持有 MayeNano 仅 Copy 不会主动释放该内存。
  * 要求释放前必须保持有效。
  * 
  * 
  * [线程]
  * callback均来自主线程。
  * API除非明确标识非线程安全，均可多线程调用
  * 
  * 
**/

#ifndef __SDK_MN_HPP__
#define __SDK_MN_HPP__


#include <string>

#ifndef MN_SDK_VERSION
#define MN_SDK_VERSION  2    // SDK版本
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


#define __MN_PLUGIN_IN__ extern "C" __declspec(dllexport)




// Maye Nano - SDK
namespace mn {


    // 事件码 / 操作码
    namespace code {


        // 插件类型
        enum class type : unsigned int {
            Nil     = 0,            // 未定义 (该类型不会被加载)
            Search  = 100,          // 插件类型-搜索
            Other   = 9999,         // 插件类型-其他  (min_ver: 7.1)
        };

        // 通知事件 _MN_Notify
        enum class notify : unsigned int {

            // 未定义 (该事件无任何通知)
            Nil = 0,
            
            // 插件事件-被载入
            //         param1: Null
            //         param2: Null
            //         return: 应返回 Null
            Load = 1000,

            // 插件事件-销毁(被禁用不会调用此事件)
            //         param1: Null
            //         param2: Null
            //         return: 应返回 Null
            Destroy = 9999,

            // 插件事件-被启用，当用户在 设置页 启用插件时，触发此事件
            //         param1: Null
            //         param2: Null
            //         return: 应返回 Null
            Enable = 2010,

            // 插件事件-被禁用，当用户在 设置页 禁用插件时，触发此事件
            //         param1: Null
            //         param2: Null
            //         return: 应返回 Null
            Disable = 2020,

            // 插件事件-打开选项，当用户点击选项，触发此事件
            //         param1: Null
            //         param2: Null
            //         return: 无选项应返回 Null
            Open_Option = 3000,



            // 插件事件-插件类型-初始化-搜索，插件类型为 mn::code::type::Search 时，触发此事件，并要求设置callback触发条件信息
            // (min_ver: 7.1)
            //         param1: 指向 _SEARCH_INFO 的指针
            //         param2: Null
            //         return: 应返回 True
            InitType_Search = 5000,
            Search_Init         = 5000,     // 此名称未来会删除，请使用InitType_Search

            // 插件事件-插件类型-初始化-其他，插件类型为 mn::code::type::Other 时，触发此事件
            // (min_ver: 7.1)
            //         param1: Null
            //         param2: Null
            //         return: 应返回 True
            InitType_Other = 5999,




            // 插件事件-菜单-创建时，触发此事件
            // (min_ver: 7.2)
            //         param1: mn::code::menuType::***
            //         param2: 数据根据 mn::code::menuType::*** 而定 
            //         return: 设置菜单条目应返回 MENU_ITEM_LIST，未设置返回 Null
            Menu_Item_Create = 6000,
            
            // 插件事件-菜单-释放上次创建时的缓存数据，触发此事件
            // (min_ver: 7.2)
            //         param1: mn::code::menuType::***
            //         param2: Null
            //         return: 应返回 Null
            Menu_Item_Free = 6001,





            // 主窗口事件-显示，触发此事件
            // (min_ver: 7.2)
            //         param1: Null
            //         param2: Null
            //         return: 无选项应返回 Null
            WinMain_Show = 7000,

            // 主窗口事件-隐藏，触发此事件
            // (min_ver: 7.2)
            //         param1: Null
            //         param2: Null
            //         return: 无选项应返回 Null
            WinMain_Hide = 7001,


            // 主窗口事件-获得焦点，触发此事件
            // (min_ver: 7.2)
            //         param1: Null
            //         param2: Null
            //         return: 无选项应返回 Null
            WinMain_SetFocus = 7002,
            
            // 主窗口事件-失去焦点，触发此事件
            // (min_ver: 7.2)
            //         param1: Null
            //         param2: Null
            //         return: 无选项应返回 Null
            WinMain_KillFocus = 7003,



        };
        

        // API 操作码
        enum class api : unsigned int {
            Nil             = 0,        // 未定义 (该操作码无任何功能)

            GetVersion      = 50,       // 获取 Maye Nano 版本号
            GetVersion2     = 51,       // 获取 Maye Nano 版本号，返回结构体   (min_ver: 7.2)
            GetSelfId       = 100,      // 获取自身ID
            GetSelfDir      = 110,      // 获取自身目录

            SetCfgItem      = 210,      // 写配置项
            GetCfgItem      = 211,      // 读配置项

            OpenWindow      = 300,      // 打开指定窗口(mn::code::openWin::***) - [非线程安全]     (min_ver: 7.1)
            LoadTheme       = 310,      // 加载主题文件(仅加载,不保存到配置文件) - [非线程安全]    (min_ver: 7.1)
            LoadLang        = 311,      // 加载语言文件(仅加载,不保存到配置文件) - [非线程安全]    (min_ver: 7.1)

            InputBoxA       = 400,      // 弹出输入框   (min_ver: 7.1)
            InputBoxW       = 401,      // 弹出输入框   (min_ver: 7.1)
            InputBoxU8      = 402,      // 弹出输入框   (min_ver: 7.1)
        };
        

        // 搜索 Item - Action
        enum class searchItemAction : unsigned int {
            Nil     = 0,            // 不执行任何操作
            Copy    = 101,          // 复制                  [ val: param_0 (u8) ]
            NewKey  = 102,          // 设置新的搜索关键词    [ val: param_0 (u8) ]
            Cmd     = 103,          // 执行 cmd 命令         [ val: param_0 (u8) ]
            Run     = 104,          // 执行 运行 命令        [ val: param_0 (u8) ]
            Fn      = 105,          // 执行自定义函数        [ val: param_0, fn: param_1 (PFN_SEARCH_ITEMACTION_FN) ]  (min_ver: 7.1)
        };
        
        // 菜单类型 (min_ver: 7.2)
        enum class menuType : unsigned int {
            Nil         = 0,            // 未定义           [ param2: Null ]
            Item        = 101,          // 项目菜单         [ param2: 指向 mn::ITEM 的指针(只读) ]
            Search      = 105,          // 搜索结果项目菜单 [ param2: 指向 mn::ITEM 的指针(只读) ]

            Top         = 110,          // 顶部主菜单       [ param2: Null ]
            TopQuick    = 111,          // 顶部快速设置单   [ param2: Null ]
        };
        

        // 窗口   (min_ver: 7.1)
        enum class openWin : unsigned int {

            BuildInfo       = 100,      // 构建信息     [param: Null]
            Update          = 101,      // 更新窗口     [param: Null]

            Set             = 102,      // 设置         [param: Null]
            EditCate        = 103,      // 编辑-分类    [unsigned int param: 分类ID] 
            EditItem        = 104,      // 编辑-项目    [unsigned int param: 项目ID]

            BuiltIn         = 105,      // 内置项目     [param: Null]

            HotKeyView      = 106,      // 热键预览     [param: Null]
            ThemeEdit       = 107,      // 主题编辑     [param: Null]

            Taskmgr         = 108,      // 任务管理器   [param: Null]
            Taskschd        = 109,      // 任务计划     [param: Null]

        };


    }
    
    

    using _MN_RESULT = long long;
    using PFN_API_FN = void* (*)(void* ctx, mn::code::api op, void* p1, void* p2, void* p3, void* p4, void* p5);
    


    // 事件通知函数指针 函数
    // _MN_RESULT _MN_Notify(mn::code::notify msg, void* param1, void* param2);
    // 
    // @param msg    消息 mn::code::notify::***
    // @param param1 参数1
    // @param param2 参数2
    using PFN_Notify = _MN_RESULT(*)(mn::code::notify msg, void* param1, void* param2);


    // 插件基本信息
    struct _PLUGIN_INFO {

        unsigned int    sdk_version     = Null;                     // SDK 版本，如与MayeNano不符则丢弃

        const char*     name            = Null;                     // u8 名称
        const char*     description     = Null;                     // u8 描述

        const char*     version         = Null;                     // u8 版本
        const char*     author          = Null;                     // u8 作者
        const char*     email           = Null;                     // u8 电子信箱
        const char*     homepage        = Null;                     // u8 主页地址

        mn::code::type  type            = mn::code::type::Nil;      // 插件类型

        PFN_Notify      fnNotify        = Null;                     // 事件通知函数指针

    };



    // 搜索 结果 Item
    struct SEARCH_RESULT_ITEM {
        unsigned int                    boost       = 0;                                    //    搜索结果权重(用于排序，数值越大越靠前)

        bool                            isWordWrap  = false;                                //    显示名称自动换行
        const char*                     name        = Null;                                 // u8 名称
        const char*                     nameSub     = Null;                                 // u8 名称-二级

        const char*                     icon        = Null;                                 //     图标(相对于插件目录)
        const unsigned char*            iconBuf     = Null;                                 //     图标数据指针[标准图片](优先级高于icon)
        int                             iconBufLen  = Null;                                 //     图标数据指针长度

        mn::code::searchItemAction      action      = mn::code::searchItemAction::Nil;      //     执行动作，mn::code::SearchItemAction::***
        const char*                     param_0     = Null;                                 //     参数 0
        void*                           param_1     = Null;                                 //     参数 1
    };

    // 搜索 结果 List
    struct SEARCH_RESULT_LIST {
        SEARCH_RESULT_ITEM*     items = Null;  // 指向 SEARCH_RESULT_ITEM 的 Array
        unsigned int            count = Null;  // items Array 的数量
    };


    // 关键词变更执行函数
    // SEARCH_RESULT_LIST _MN_Search_Callback(const char* prefix, const char* key, const char* key_low);
    // 
    // @param prefix   匹配成功的前缀，如果是正则匹配成功则参数值为空字符串
    // @param key      关键词[不包含前缀]
    // @param key_low  关键词[不包含前缀](小写)
    using PFN_SEARCH_CALLBACK = SEARCH_RESULT_LIST(*)(const char* prefix, const char* key, const char* key_low);

    // 搜索ItemAction(执行自定义函数)    (min_ver: 7.1)
    // int _MN_Search_ItemAction_FN(const char* val, const char* searchText);
    // 
    // @param val           来自 SEARCH_RESULT_ITEM.param_0 的值
    // @param searchText    搜索框的内容
    // @return 返回 Null 执行默认后续动作，返回 True 阻止关闭主窗口与搜索页面
    using PFN_SEARCH_ITEMACTION_FN = int(*)(const char* val, const char* searchText);

    // 搜索缓存释放(释放上次搜索的缓存)
    // void _MN_Search_Free_Callback();
    using PFN_SEARCH_FREE_CALLBACK = void (*)();


    // 搜索 信息
    struct _SEARCH_INFO {
        const char*     name            = Null;         // u8 名称
        const char*     desc            = Null;         // u8 描述
        const char*     icon            = Null;         //    图标(相对于插件目录)
        unsigned int    boost           = Null;         //    搜索结果权重(用于排序，数值越大越靠前)
    
        const char*     keys            = Null;         // u8 关键字[以 \0 作为分隔 \0\0 作为结束符](可选，keys与regex必须保证设置其中一个)
    
        const char*     regex           = Null;         //    正则匹配(可选，keys与regex必须保证设置其中一个)
        bool            isRegexMatch    = false;        //    正则匹配匹配模式，false=搜索子串匹配，true=全文精准匹配，
    
        bool            isGlobalResults = false;        //    是否允许出现在全局结果内(性能影响)
    
        PFN_SEARCH_CALLBACK      fn      = Null;        //    关键词变更执行函数
        PFN_SEARCH_FREE_CALLBACK fn_free = Null;        //    搜索缓存释放(释放上次搜索的缓存)
    
    };


    // 版本信息 (min_ver: 7.1)
    struct VERSION {
        unsigned int major;     // 主
        unsigned int minor;     // 次
        unsigned int revision;  // 修正
        unsigned int build;     // 构建
    };


    // Item (min_ver: 7.2)
    struct ITEM {
        unsigned int	idCate;			// ID-分类
        unsigned int    idParent;       // 父级ID(用于虚拟目录，值对应项目ID，顶级为0)
        unsigned int	id;				// ID

        unsigned int	flags;			// ItemFlags_

        unsigned int	order;			// 排序
        unsigned int	runCount;		// 启动次数

        const char* key;		// 热键
        const char* keyRange;	// 热键生效范围

        const char* name;		// 名称
        const char* uri;		// 位置/链接，也可能是"脚本数据"通过 ItemFlags_TypeScript 判断。
        const char* param;		// 启动参数
        const char* dir;		// 运行目录
        const char* t;			// 备注
        const char* icon;		// 图标
        const char* kw;         // 搜索关键词

    };


    // 点击菜单项目时的回调 (min_ver: 7.2)
    // void _MN_Menu_Item_Callback(void* param_0, void* param_1, void* param_2);
    // 参数：
    // param_0 = mn::code::menuType::Item       : [ param_1: mn::MENU_ITEM*, param_2: mn::ITEM* ]
    // param_0 = mn::code::menuType::Top        : [ param_1: mn::MENU_ITEM*, param_2: Null ]
    // param_0 = mn::code::menuType::TopQuick   : [ param_1: mn::MENU_ITEM*, param_2: Null ]
    using PFN_MENU_ITEM_CALLBACK = void (*)(void* param_0, void* param_1, void* param_2);

    // Menu Item (min_ver: 7.2)
    // 需确保 mn::code::notify::Menu_Item_Free 消息前数据有效
    struct MENU_ITEM {
        unsigned int    id          = Null;		//    ID (用于识别点击哪个)
        const char*     icon        = Null;     //    图标 (保留，未开放)
        const char*     name        = Null;     // u8 名称
        bool            selected    = false;    //    是否选择 (内部不会维护选择状态，需自行处理)
        bool            enabled     = true;     //    是否启用 (禁用或启用)

        // 点击菜单项目时的回调
        PFN_MENU_ITEM_CALLBACK* fn  = Null;
    };

    // Menu Item List (min_ver: 7.2)
    // 需确保 mn::code::notify::Menu_Item_Free 消息前数据有效
    struct MENU_ITEM_LIST {
        MENU_ITEM*      items = Null;  // 指向 MENU_ITEM 的 Array
        unsigned int    count = Null;  // items Array 的数量
    };

    

    inline PFN_API_FN   _MN_API_FN  = Null;        // API Ptr
    inline void*        _MN_CTX     = Null;        // Plugin Context


    namespace Api {


        void* Call(mn::code::api op, void* param_1 = Null, void* param_2 = Null, void* param_3 = Null, void* param_4 = Null, void* param_5 = Null) {
            if (!_MN_API_FN || !_MN_CTX) return Null;
            return _MN_API_FN(_MN_CTX, op, param_1, param_2, param_3, param_4, param_5);
        }

        std::string GetApiString(mn::code::api op, size_t bufSize = 256) {
            std::string buf(bufSize, '\0');
            size_t ws = (size_t)Call(op, buf.data(), (void*)buf.size());
            buf.resize((std::min)(ws, buf.size()));
            return buf;
        }


        // 获取 Maye Nano 版本号
        // @return std::string 如:"1.0.0.1"
        std::string GetVersion() {
            return GetApiString(mn::code::api::GetVersion, 50);
        }

        // 获取 Maye Nano 版本号
        // (min_ver: 7.2)
        // @return 返回结构体
        mn::VERSION GetVersion2() {

            mn::VERSION version{};
            if (Call(mn::code::api::GetVersion2, &version)) {
                return version;
            }

            return {};
        }


        // 获取自身ID
        // @return std::string 如:"mn.cc.arae.hash"
        std::string GetSelfId() {
            return GetApiString(mn::code::api::GetSelfId, 512);
        }

        // 获取自身目录
        // @return std::string 如:".\plugin\mn.cc.arae.hash\"
        std::string GetSelfDir() {
            return GetApiString(mn::code::api::GetSelfDir, 2048);
        }



        // 写配置项
        // @return bool
        bool SetCfgItem(const char* key, const char* val) {
            return (bool)Call(mn::code::api::SetCfgItem, (void*)key, (void*)val);
        }

        // 读配置项
        // @param key
        // @param delVal 默认值
        // @param bufSize 读取缓冲区尺寸
        // @return std::string
        std::string GetCfgItem(const char* key, const char* delVal = Null, size_t bufSize = 200) {
            std::string buf(bufSize, '\0');
            size_t ws = (size_t)Call(mn::code::api::GetCfgItem, (void*)key, (void*)delVal, buf.data(), (void*)buf.size());
            buf.resize((std::min)((size_t)ws, buf.size()));
            return buf;
        }



        // 打开指定窗口 - [非线程安全]
        // (min_ver: 7.1)
        // @param ow    要打开的窗口
        // @param param 传递的参数，详见 mn::code::openWin::***
        // @return bool
        bool OpenWindow(mn::code::openWin ow, void* param = Null) {
            return (bool)Call(mn::code::api::OpenWindow, (void*)ow, param);
        }

        // 加载指定主题文件(仅加载,不保存到配置文件) - [非线程安全]
        // (min_ver: 7.1)
        // @param themeFileName [u8]要载入的主题文件名(含后缀)
        // @return void
        void LoadTheme(const char* themeFileName) {
            Call(mn::code::api::LoadTheme, (void*)themeFileName);
        }

        // 加载指定语言文件(仅加载,不保存到配置文件) - [非线程安全]
        // (min_ver: 7.1)
        // @param langFileName [u8]要载入的语言文件名(含后缀)
        // @return void
        void LoadLang(const char* langFileName) {
            Call(mn::code::api::LoadLang, (void*)langFileName);
        }



        // INPUT_BOX (min_ver: 7.2)
        // 需确保 mn::code::api::InputBox 返回前前数据有效
        struct INPUT_BOX {
            const char* title               = Null;     // 窗口标题
            const char* msg                 = Null;     // 提示信息
            const char* initialText         = Null;     // 初始文本

            int inputMode                   = 1;        // 输入方式，参数值可以为以下值： 1、输入文本； 2、输入整数； 3、输入小数(未实现)； 4、输入密码(不支持多行)。
            bool multiLineEdit              = false;    // 是否为多行编辑框

            const char* btnTextOK           = Null;     // 确认按钮标题
            const char* m_btnTextCancel     = Null;     // 取消按钮标题

            int msgHeight                   = 45;       // 提示标签高度
            int winWidth                    = 390;      // 窗口宽度
            
            int hwnd_parent                 = Null;     // 父窗口句柄，-1表示使用主窗口句柄

            struct  {
                long left   = 10;
                long top    = 10;
                long right  = 10;
                long bottom = 10;
            } padding; // 内边距
        };
        // INPUT_BOX (min_ver: 7.2)
        // 需确保 mn::code::api::InputBox 返回前前数据有效
        struct INPUT_BOXW {
            const wchar_t* title            = Null;     // 窗口标题
            const wchar_t* msg              = Null;     // 提示信息
            const wchar_t* initialText      = Null;     // 初始文本

            int inputMode                   = 1;        // 输入方式，参数值可以为以下值： 1、输入文本； 2、输入整数； 3、输入小数(未实现)； 4、输入密码(不支持多行)。
            bool multiLineEdit              = false;    // 是否为多行编辑框

            const wchar_t* btnTextOK        = Null;     // 确认按钮标题
            const wchar_t* m_btnTextCancel  = Null;     // 取消按钮标题

            int msgHeight                   = 45;       // 提示标签高度
            int winWidth                    = 390;      // 窗口宽度

            int hwnd_parent                 = Null;     // 父窗口句柄，-1表示使用主窗口句柄

            struct {
                long left   = 10;
                long top    = 10;
                long right  = 10;
                long bottom = 10;
            } padding; // 内边距
        };

        // 弹出输入框  (min_ver: 7.2)
        // 
        // @param buf       [out] 输入字符串指针
        // @param bufLen    [in]  长度
        // 
        // @return  true  = 点击确认; 
        //          false = 点击取消或者关闭窗口; 
        bool InputBoxA(INPUT_BOX* ib, char* buf, unsigned int bufLen) {
            return Call(mn::code::api::InputBoxA, (void*)ib, (void*)buf, (void*)bufLen);
        }
        bool InputBoxW(INPUT_BOXW* ib, wchar_t* buf, unsigned int bufLen) {
            return Call(mn::code::api::InputBoxW, (void*)ib, (void*)buf, (void*)bufLen);
        }
        bool InputBoxU8(INPUT_BOX* ib, char* buf, unsigned int bufLen) {
            return Call(mn::code::api::InputBoxU8, (void*)ib, (void*)buf, (void*)bufLen);
        }

    }


    
}






#endif //__SDK_MN_HPP__
