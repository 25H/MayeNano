/**
 * 
 * MayeNano minimum version:   7.1.x.x
 * C++ minimum version:        C++17
 * Architecture requirement:   x64 (64-bit)
 * Recommended compiler:       MSVC v143 or later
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
 * [插件类型]
 * 为避免影响整体性能及稳定性，插件必须严格遵循预定义的插件类型(mn::code::type::***)，不得随意指定或使用不符合规范的类型。
 * 
 * 
**/

#ifndef __SDK_MN_HPP__
#define __SDK_MN_HPP__


#include <string>
#include <algorithm>
#include <cstdint>
#include <cstddef>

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

            // 插件事件-插件类型-初始化-其他，插件类型为 mn::code::type::Other 时，触发此事件
            // (min_ver: 7.1)
            //         param1: Null
            //         param2: Null
            //         return: 应返回 True
            InitType_Other = 5999,


            
            // 插件事件-菜单-创建时，触发此事件
            // (min_ver: 7.2)
            //         param1: mn::code::menuType::***
            //         param2: 
            //              mn::code::menuType::Cate        : [ param2: unsigned int 当前分类ID ]   (min_ver: 7.3)
            //              mn::code::menuType::Item        : [ param2: unsigned int 当前项目ID ]
            //              mn::code::menuType::Search      : [ param2: unsigned int 当前项目ID ]
            //              mn::code::menuType::Top         : [ param2: Null ]
            //              mn::code::menuType::TopQuick    : [ param2: Null ]
            // 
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
            Nil                     = 0,        // 未定义 (该操作码无任何功能)

            MemCreate               = 5,        // 申请内存
            MemFree                 = 6,        // 释放内存

            GetHwndMain             = 10,       // 获取主窗口句柄   (min_ver: 7.3)

            GetVersion              = 50,       // 获取 Maye Nano 版本号
            GetVersion2             = 51,       // 获取 Maye Nano 版本号，返回结构体   (min_ver: 7.2)
            GetSelfId               = 100,      // 获取自身ID
            GetSelfDir              = 110,      // 获取自身目录

            SetCfgItem              = 210,      // 写配置项
            GetCfgItem              = 211,      // 读配置项

            OpenWindow              = 300,      // 打开指定窗口(mn::code::openWin::***) - [非线程安全]     (min_ver: 7.1)
            LoadTheme               = 310,      // 加载主题文件(仅加载,不保存到配置文件) - [非线程安全]    (min_ver: 7.1)
            LoadLang                = 311,      // 加载语言文件(仅加载,不保存到配置文件) - [非线程安全]    (min_ver: 7.1)

            AddCate                 = 350,      // 添加分类                                                           - [非线程安全]   (min_ver: 7.3)
            AddItem                 = 351,      // 添加项目                                                           - [非线程安全]   (min_ver: 7.3)
            DelCate                 = 352,      // 删除分类 (删除分类，同时删除其下的所有项目)                        - [非线程安全]   (min_ver: 7.3)
            DelItem                 = 353,      // 删除项目 (如果是虚拟目录，则删除虚拟目录与虚拟目录下的所有子项)    - [非线程安全]   (min_ver: 7.3)
            EditCate                = 354,      // 编辑分类                                                           - [非线程安全]   (min_ver: 7.3)
            EditItem                = 355,      // 编辑项目                                                           - [非线程安全]   (min_ver: 7.3)
            GetCate                 = 356,      // 获取分类                                                           - [非线程安全]   (min_ver: 7.3)
            GetItem                 = 357,      // 获取项目                                                           - [非线程安全]   (min_ver: 7.3)
            GetCateList             = 358,      // 获取分类列表                                                       - [非线程安全]   (min_ver: 7.3)
            GetItemList             = 359,      // 获取项目列表                                                       - [非线程安全]   (min_ver: 7.3)

            GetCurCateId            = 360,      // 获取当前分类ID                                                     - [非线程安全]   (min_ver: 7.3)
            GetCurVirtualFolderId   = 361,      // 获取当前虚拟目录ID                                                 - [非线程安全]   (min_ver: 7.3)

            RunItem                 = 365,      // 运行项目                                                           - [非线程安全]   (min_ver: 7.3)

            InputBoxA               = 400,      // 弹出输入框   (min_ver: 7.3)
            InputBoxW               = 401,      // 弹出输入框   (min_ver: 7.3)
            InputBoxU8              = 402,      // 弹出输入框   (min_ver: 7.3)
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
            Nil         = 0,            // 未定义
            Cate        = 100,          // 分类菜单   (min_ver: 7.3)
            Item        = 101,          // 项目菜单
            Search      = 105,          // 搜索结果项目菜单

            Top         = 110,          // 顶部主菜单
            TopQuick    = 111,          // 顶部快速设置菜单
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


    // Item Flags (min_ver: 7.3)
    enum ITEM_FLAGS {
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


    // CATE (min_ver: 7.3)
    struct CATE {
        unsigned int    id;		    // ID
        
        unsigned int	order;	    // 排序
        unsigned int    flags;	    // 

        const char*     name;	    // 名称

        // 视图
        struct {
            unsigned short list;	// 列表类型，val: 0=使用全局设置; 1=图标; 2=列表; 3=平铺(多列);
            unsigned short size;	// 尺寸，val: 0=使用全局设置; 1=中等; 2=小图标; 3=大图标;
            unsigned short name;	// 名称显示(仅限图标)，val: 0=使用全局设置; 1=一行; 2=不显示名称; 3=两行; 4=三行;
        } view;
        
        // 排序方式
        struct {
            unsigned short type;    // 排序类型，val: 0=自由(默认); 1=名称; 2=类型; 3=打开次数; 4=创建时间; 5=上次运行时间; 6=上次编辑时间;
            bool desc;              // 是否为降序，false=升序，true=降序
        } sort;

    };

    // Item (min_ver: 7.2)
    struct ITEM {
        unsigned int	idCate;			// ID-分类
        unsigned int    idParent;       // 父级ID(用于虚拟目录，值对应项目ID，顶级为0)
        unsigned int	id;				// ID

        unsigned int	flags;			// ITEM_FLAGS

        unsigned int	order;			// 排序
        unsigned int	runCount;		// 启动次数

        const char*     key;		    // 热键
        const char*     keyRange;	    // 热键生效范围

        const char*     name;		    // 名称
        const char*     uri;		    // 位置/链接，也可能是"脚本数据"通过 ITEM_FLAGS > TypeScript 判断。
        const char*     param;		    // 启动参数
        const char*     dir;		    // 运行目录
        const char*     t;			    // 备注
        const char*     icon;		    // 图标
        const char*     kw;             // 搜索关键词

    };


    // 点击菜单项目时的回调 (min_ver: 7.2)
    // void _MN_Menu_Item_Callback(void* param_0, void* param_1, void* param_2);
    // 参数：
    // param_0 = mn::code::menuType::Cate       : [ param_1: mn::MENU_ITEM*, param_2: unsigned int 当前分类ID ]
    // param_0 = mn::code::menuType::Item       : [ param_1: mn::MENU_ITEM*, param_2: unsigned int 当前项目ID ]
    // param_0 = mn::code::menuType::Search     : [ param_1: mn::MENU_ITEM*, param_2: unsigned int 当前项目ID ]
    // param_0 = mn::code::menuType::Top        : [ param_1: mn::MENU_ITEM*, param_2: Null ]
    // param_0 = mn::code::menuType::TopQuick   : [ param_1: mn::MENU_ITEM*, param_2: Null ]
    using PFN_MENU_ITEM_CALLBACK = void (*)(void* param_0, void* param_1, void* param_2);

    // Menu Item (min_ver: 7.2)
    // 需确保 mn::code::notify::Menu_Item_Free 消息前数据有效
    struct MENU_ITEM {
        unsigned int    idMenu      = Null;		//    ID (用于识别点击哪个)
        const char*     icon        = Null;     //    图标 (保留，未开放)
        const char*     name        = Null;     // u8 名称
        bool            selected    = false;    //    是否选择 (内部不会维护选择状态，需自行处理)
        bool            enabled     = true;     //    是否启用 (禁用或启用)

        // 点击菜单项目时的回调
        PFN_MENU_ITEM_CALLBACK fn  = Null;
    };

    // Menu Item List (min_ver: 7.2)
    // 需确保 mn::code::notify::Menu_Item_Free 消息前数据有效
    struct MENU_ITEM_LIST {
        MENU_ITEM*      items = Null;  // 指向 MENU_ITEM 的 Array
        unsigned int    count = Null;  // items Array 的数量
    };

    

    inline PFN_API_FN   _MN_API_FN  = Null;        // API Ptr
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

    inline unsigned int toUInt(void* ptr) {
        return static_cast<unsigned int>(reinterpret_cast<uintptr_t>(ptr));
    }




    namespace Api {


        void* Call(mn::code::api op, void* param_1 = Null, void* param_2 = Null, void* param_3 = Null, void* param_4 = Null, void* param_5 = Null) {
            if (!_MN_API_FN || !_MN_CTX) return Null;
            return _MN_API_FN(_MN_CTX, op, param_1, param_2, param_3, param_4, param_5);
        }

        std::string GetApiString(mn::code::api op, size_t bufSize = 256) {
            std::string buf(bufSize, '\0');
            size_t ws = (size_t)Call(op, buf.data(), toPtr(buf.size()));
            buf.resize((std::min)(ws, buf.size()));
            return buf;
        }

        // 申请内存
        // @param size 申请的内存大小（字节）
        // @return 成功返回指针，失败返回 Null
        void* MemCreate(unsigned long size) {
            return Call(mn::code::api::MemCreate, toPtr(size));
        }

        // 释放由 MemCreate 申请的内存
        // @param ptr 需要释放的地址
        // @return void
        void MemFree(void* ptr) {
            Call(mn::code::api::MemFree, ptr);
        }



        // 获取主窗口句柄
        // (min_ver: 7.3)
        // 
        // @return void* HWND
        void* GetHwndMain() {
            return Call(mn::code::api::GetHwndMain);
        }

        // 获取 Maye Nano 版本号
        // @return std::string 如:"1.0.0.1"
        std::string GetVersion() {
            return GetApiString(mn::code::api::GetVersion, 50);
        }

        // 获取 Maye Nano 版本号
        // (min_ver: 7.2)
        // 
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
            return Call(mn::code::api::SetCfgItem, toPtr(key), toPtr(val));
        }

        // 读配置项
        // @param key
        // @param delVal 默认值
        // @param bufSize 读取缓冲区尺寸
        // @return std::string
        std::string GetCfgItem(const char* key, const char* delVal = Null, size_t bufSize = 200) {
            std::string buf(bufSize, '\0');
            size_t ws = (size_t)Call(mn::code::api::GetCfgItem, toPtr(key), toPtr(delVal), buf.data(), toPtr(buf.size()));
            buf.resize((std::min)((size_t)ws, buf.size()));
            return buf;
        }



        // 打开指定窗口 - [非线程安全]
        // (min_ver: 7.1)
        // 
        // @param ow    要打开的窗口
        // @param param 传递的参数，详见 mn::code::openWin::***
        // @return bool
        bool OpenWindow(mn::code::openWin ow, void* param = Null) {
            return Call(mn::code::api::OpenWindow, reinterpret_cast<void*>(static_cast<uintptr_t>(ow)), param);
        }

        // 加载指定主题文件(仅加载,不保存到配置文件) - [非线程安全]
        // (min_ver: 7.1)
        // 
        // @param themeFileName [u8]要载入的主题文件名(含后缀)
        // @return void
        void LoadTheme(const char* themeFileName) {
            Call(mn::code::api::LoadTheme, toPtr(themeFileName));
        }

        // 加载指定语言文件(仅加载,不保存到配置文件) - [非线程安全]
        // (min_ver: 7.1)
        // 
        // @param langFileName [u8]要载入的语言文件名(含后缀)
        // @return void
        void LoadLang(const char* langFileName) {
            Call(mn::code::api::LoadLang, toPtr(langFileName));
        }




        // ADD_CATE (min_ver: 7.3)
        struct ADD_CATE {
            const char* name = Null;        // u8 名称
            unsigned int flags = Null;      //    此项请保持为 Null，后续可能会开放

            // 视图
            struct {
                unsigned short list = Null;	// 列表类型，val: 0=使用全局设置; 1=图标; 2=列表; 3=平铺(多列);
                unsigned short size = Null;	// 尺寸，val: 0=使用全局设置; 1=中等; 2=小图标; 3=大图标;
                unsigned short name = Null;	// 名称显示(仅限图标)，val: 0=使用全局设置; 1=一行; 2=不显示名称; 3=两行; 4=三行;
            } view;
        };

        // 添加分类
        // (min_ver: 7.3)
        // 
        // @param cate 分类信息
        // @return unsigned int 成功返回 分类ID，失败返回 0
        unsigned int AddCate(ADD_CATE cate) {
            return toUInt(Call(mn::code::api::AddCate, &cate));
        }
        unsigned int AddCate(ADD_CATE* cate) {
            return toUInt(Call(mn::code::api::AddCate, cate));
        }
        

        // ADD_ITEM (min_ver: 7.3)
        struct ADD_ITEM {
            unsigned int	idCate;			// ID-分类
            unsigned int    idParent;       // 父级ID(用于虚拟目录，值对应项目ID，顶级为0)

            unsigned int	flags;			// ITEM_FLAGS

            const char*     key;		    // 热键
            const char*     keyRange;	    // 热键生效范围

            const char*     name;		    // 名称
            const char*     uri;		    // 位置/链接，也可能是"脚本数据"通过 ITEM_FLAGS > TypeScript 判断。
            const char*     param;		    // 启动参数
            const char*     dir;		    // 运行目录
            const char*     t;			    // 备注
            const char*     icon;		    // 图标
            const char*     kw;             // 搜索关键词
        };

        // 添加项目
        // (min_ver: 7.3)
        // 
        // @param item 项目信息
        // @return unsigned int 成功返回 项目ID，失败返回 0
        unsigned int AddItem(ADD_ITEM item) {
            return toUInt(Call(mn::code::api::AddItem, &item));
        }
        unsigned int AddItem(ADD_ITEM* item) {
            return toUInt(Call(mn::code::api::AddItem, item));
        }


        // 删除分类 (删除分类，同时删除其下的所有项目)
        // (min_ver: 7.3)
        // 
        // @param idCate 分类ID
        // @return bool
        bool DelCate(unsigned int idCate) {
            return Call(mn::code::api::DelCate, toPtr(idCate));
        }
        

        // 删除项目 (如果是虚拟目录，则删除虚拟目录与虚拟目录下的所有子项)
        // (min_ver: 7.3)
        // 
        // @param idItem 项目ID
        // @return bool
        bool DelItem(unsigned int idItem) {
            return Call(mn::code::api::DelItem, toPtr(idItem));
        }


        // EDIT_CATE_TYPE (min_ver: 7.3)
        enum class EDIT_CATE_TYPE : unsigned int {
            Name        = 10,       // [const char*]    u8 名称
            Flags       = 20,       // [unsigned int]

            View_List   = 30,     // [unsigned short]   视图，列表类型，val: 0=使用全局设置; 1=图标; 2=列表; 3=平铺(多列);
            View_Size   = 31,     // [unsigned short]   视图，尺寸，val: 0=使用全局设置; 1=中等; 2=小图标; 3=大图标;
            View_Name   = 32,     // [unsigned short]   视图，名称显示(仅限图标)，val: 0=使用全局设置; 1=一行; 2=不显示名称; 3=两行; 4=三行;

            Sort_Type   = 40,     // [unsigned short]   排序类型，val: 0=自由(默认); 1=名称; 2=类型; 3=打开次数; 4=创建时间; 5=上次运行时间; 6=上次编辑时间;
            Sort_Desc   = 41,     // [bool]             是否为降序，false=升序，true=降序
        };
        
        // 编辑分类
        // (min_ver: 7.3)
        // 
        // @param idCate 分类ID
        // @param type   编辑类型
        // @param value  编辑值, 具体类型请参考 EDIT_CATE_TYPE
        // @return bool
        bool EditCate(unsigned int idCate, EDIT_CATE_TYPE type, void* value) {
            return Call(mn::code::api::EditCate, toPtr(idCate), reinterpret_cast<void*>(static_cast<uintptr_t>(type)), value);
        }


        // EDIT_ITEM_TYPE (min_ver: 7.3)
        enum class EDIT_ITEM_TYPE : unsigned int {
            idCate      = 10,   // [unsigned int]      分类ID
            idParent    = 11,   // [unsigned int]      父级ID(用于虚拟目录，值对应项目ID，顶级为0)

            Flags       = 20,   // [unsigned int]      ITEM_FLAGS

            Order       = 30,   // [unsigned int]      排序
            RunCount    = 31,   // [unsigned int]      启动次数

            ColName     = 40,   // [unsigned int]      名称颜色

            Key         = 50,   // [const char*]    u8 热键
            KeyRange    = 51,   // [const char*]    u8 热键生效范围

            Name        = 60,   // [const char*]    u8 名称
            Uri         = 61,   // [const char*]    u8 位置/链接，也可能是"脚本数据"通过 ITEM_FLAGS > TypeScript 判断。
            Param       = 62,   // [const char*]    u8 启动参数
            Dir         = 63,   // [const char*]    u8 运行目录
            T           = 64,   // [const char*]    u8 备注
            Icon        = 65,   // [const char*]    u8 图标
            Kw          = 66,   // [const char*]    u8 搜索关键词
        };

        // 编辑项目
        // (min_ver: 7.3)
        // 
        // @param idItem 项目ID
        // @param type   编辑类型
        // @param value  编辑值, 具体类型请参考 EDIT_ITEM_TYPE
        // @return bool
        bool EditItem(unsigned int idItem, EDIT_ITEM_TYPE type, void* value) {
            return Call(mn::code::api::EditItem, toPtr(idItem), reinterpret_cast<void*>(static_cast<uintptr_t>(type)), value);
        }


        // 获取分类
        // (min_ver: 7.3)
        // 
        // 指针数据生命周期至下次调用前，释放数据应再次调用此函数并将参数idCate设为0
        // 
        // @param idCate 分类ID，传入 0 时释放上一次获取的项目数据
        // @return CATE* 成功返回 指向 CATE 的指针(数据由于MayeNano持有,不应修改或释放)，失败返回 Null
        CATE* GetCate(unsigned int idCate) {
            return (CATE*)Call(mn::code::api::GetCate, toPtr(idCate));
        }

        // 获取项目
        // (min_ver: 7.3)
        // 
        // 指针数据生命周期至下次调用前，释放数据应再次调用此函数并将参数idItem设为0
        // 
        // @param idItem 项目ID，传入 0 时释放上一次获取的项目数据
        // @return ITEM* 成功返回 指向 ITEM 的指针(数据由于MayeNano持有,不应修改或释放)，失败返回 Null
        ITEM* GetItem(unsigned int idItem) {
            return (ITEM*)Call(mn::code::api::GetItem, toPtr(idItem));
        }

        // 获取分类列表
        // (min_ver: 7.3)
        // 
        // @param data  [out] 分类 ID 数组的指针，内存由 API 分配，必须使用 mn::Api::MemFree 释放
        // @param count [out] 分类数量
        // 
        // @return true 成功(即使count为0也会返回true)，false 失败
        bool GetCateList(unsigned int** data, unsigned int* count) {
            return Call(mn::code::api::GetCateList, data, count);
        }

        // 获取项目列表
        // (min_ver: 7.3)
        // 
        // 筛选规则:
        //          idCate != 0 && idFolder != 0 : 匹配指定分类和虚拟目录
        //          idCate != 0 && idFolder == 0 : 匹配指定分类下的根目录项目
        //          idCate == 0 && idFolder != 0 : 匹配指定虚拟目录下的项目
        //          idCate == 0 && idFolder == 0 : 暂不支持
        // 
        // @param idCate    [in]  筛选条件，分类 ID
        // @param idFolder  [in]  筛选条件，虚拟目录 ID，0 表示根目录
        // @param data      [out] 项目 ID 数组的指针，内存由 API 分配，必须使用 mn::Api::MemFree 释放
        // @param count     [out] 项目数量
        // 
        // @return true 成功(即使count为0也会返回true)，false 失败
        bool GetItemList(unsigned int idCate, unsigned int idFolder, unsigned int** data, unsigned int* count) {
            return Call(mn::code::api::GetItemList, toPtr(idCate), toPtr(idFolder), data, count);
        }

        // 获取当前分类ID
        // (min_ver: 7.3)
        // 
        // @return unsigned int 成功返回 当前分类ID，失败返回 0
        unsigned int GetCurCateId() {
            return toUInt(Call(mn::code::api::GetCurCateId));
        }


        // 获取当前虚拟目录ID
        // (min_ver: 7.3)
        // 
        // @return unsigned int 成功返回 当前虚拟目录ID(ITEM.idParent)，失败返回 0，未打开虚拟目录也会返回 0
        unsigned int GetCurVirtualFolderId() {
            return toUInt(Call(mn::code::api::GetCurVirtualFolderId));
        }


        // 运行项目
        // (min_ver: 7.3)
        // 
        // @param idItem 项目ID
        // @return bool
        bool RunItem(unsigned int idItem) {
            return Call(mn::code::api::RunItem, toPtr(idItem));
        }




        // INPUT_BOX (min_ver: 7.3)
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
            
            void* hwnd_parent               = Null;     // 父窗口句柄，-1表示使用主窗口句柄

            struct  {
                long left   = 10;
                long top    = 10;
                long right  = 10;
                long bottom = 10;
            } padding; // 内边距
        };
        // INPUT_BOX (min_ver: 7.3)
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

            void* hwnd_parent               = Null;     // 父窗口句柄，-1表示使用主窗口句柄

            struct {
                long left   = 10;
                long top    = 10;
                long right  = 10;
                long bottom = 10;
            } padding; // 内边距
        };

        // 弹出输入框
        // (min_ver: 7.3)
        // 
        // @param buf       [out] 输入字符串指针
        // @param bufLen    [in]  长度
        // 
        // @return  true  = 点击确认; 
        //          false = 点击取消或者关闭窗口; 
        bool InputBoxA(INPUT_BOX* ib, char* buf, unsigned int bufLen) {
            return Call(mn::code::api::InputBoxA,
                static_cast<void*>(ib),
                static_cast<void*>(buf),
                reinterpret_cast<void*>(static_cast<uintptr_t>(bufLen))
            );
        }
        bool InputBoxW(INPUT_BOXW* ib, wchar_t* buf, unsigned int bufLen) {
            return Call(mn::code::api::InputBoxW,
                static_cast<void*>(ib),
                static_cast<void*>(buf),
                reinterpret_cast<void*>(static_cast<uintptr_t>(bufLen))
            );
        }
        bool InputBoxU8(INPUT_BOX* ib, char* buf, unsigned int bufLen) {
            return Call(mn::code::api::InputBoxU8,
                static_cast<void*>(ib),
                static_cast<void*>(buf),
                reinterpret_cast<void*>(static_cast<uintptr_t>(bufLen))
            );
        }

    }


    
}






#endif //__SDK_MN_HPP__
