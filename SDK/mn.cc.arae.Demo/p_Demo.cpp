#include "SDK_MN.hpp"

#include <Windows.h>
#include <deque>
#include <vector>
#include <string>
#include <format>
#include <iostream>




std::vector<mn::SEARCH_RESULT_ITEM> search_results;

std::vector<mn::MENU_ITEM> menu_item;
mn::MENU_ITEM_LIST menu_list;

std::deque<std::string> search_string_pool;// 字符串池
const char* ssp(const std::string& s) {
    return search_string_pool.emplace_back(s).c_str();
}
void search_clean() {
    std::vector<mn::SEARCH_RESULT_ITEM>().swap(search_results);
    std::deque<std::string>().swap(search_string_pool);
}

unsigned char _testImgBlack[] = { 0x89, 0x50, 0x4E, 0x47, 0x0D, 0x0A, 0x1A, 0x0A, 0x00, 0x00, 0x00, 0x0D, 0x49, 0x48, 0x44,
0x52, 0x00, 0x00, 0x00, 0x20, 0x00, 0x00, 0x00, 0x20, 0x01, 0x03, 0x00, 0x00, 0x00, 0x49,
0xB4, 0xE8, 0xB7, 0x00, 0x00, 0x00, 0x06, 0x50, 0x4C, 0x54, 0x45, 0x00, 0x00, 0x00, 0x00,
0x00, 0x00, 0xA5, 0x67, 0xB9, 0xCF, 0x00, 0x00, 0x00, 0x01, 0x74, 0x52, 0x4E, 0x53, 0x00,
0x40, 0xE6, 0xD8, 0x66, 0x00, 0x00, 0x00, 0x19, 0x49, 0x44, 0x41, 0x54, 0x08, 0xD7, 0x63,
0xF8, 0xC3, 0xC0, 0x60, 0x8F, 0x9B, 0x20, 0x06, 0xB0, 0x3F, 0xC0, 0x43, 0x10, 0x06, 0xF8,
0x5D, 0x00, 0x00, 0x5A, 0x19, 0x14, 0x2F, 0xD4, 0x17, 0x7F, 0x9C, 0x00, 0x00, 0x00, 0x00,
0x49, 0x45, 0x4E, 0x44, 0xAE, 0x42, 0x60, 0x82 };


// 释放上次搜索的缓存
void _MN_Search_Free_Callback() {
    search_clean();
}

// 搜索ItemAction(执行自定义函数)
int _MN_Search_ItemAction_FN(const char* val, const char* searchText) {
    
    MessageBoxA(
        (HWND)mn::Api::GetHwndMain(),
        std::format(
            "val: {}\nsearchText: {}",
            val,
            searchText
        ).c_str(),
        "", 0);

    //return True;// 阻止关闭主窗口与搜索页面
    return Null;// 执行默认后续动作
}
int _MN_Search_ItemAction_InputBox(const char* val, const char* searchText) {

    mn::Api::INPUT_BOXW ib;
    ib.title = L"inputBox:",
    ib.msg = L"test";
    ib.initialText = L"def";
    ib.hwnd_parent = (void*)-1;

    std::wstring str(100, L'\0');
    bool b = mn::Api::InputBoxW(&ib, str.data(), str.size());
    
    MessageBoxW(
        (HWND)mn::Api::GetHwndMain(),
        std::format(
            L"in: {}\ntext: {}",
            (b ? L"true" : L"false"),
            str
        ).c_str(),
        L"", 0);

    return True;
}

// 关键词变更
mn::SEARCH_RESULT_LIST _MN_Search_Callback(const char* prefix, const char* key, const char* key_low) {

    mn::SEARCH_RESULT_ITEM a;
    a.boost = 300;
    a.iconBuf = (const unsigned char*)&_testImgBlack;
    a.iconBufLen = sizeof(_testImgBlack);

    // 设置新key
    a.name = "new key";
    a.nameSub = "set key: demo new-key";
    a.action = mn::code::searchItemAction::NewKey;
    a.param_0 = "demo new-key";
    --a.boost;
    search_results.emplace_back(a);

    // MayeNano版本号
    a.name = "GetVersion";
    a.nameSub = ssp(mn::Api::GetVersion());
    a.action = mn::code::searchItemAction::Nil;
    --a.boost;
    search_results.emplace_back(a);

    // 自身Id
    a.name = "GetSelfId";
    a.nameSub = ssp(mn::Api::GetSelfId());
    a.action = mn::code::searchItemAction::Nil;
    --a.boost;
    search_results.emplace_back(a);

    // 自身目录
    a.name = "GetSelfDir";
    a.nameSub = ssp(mn::Api::GetSelfDir());
    a.action = mn::code::searchItemAction::Nil;
    --a.boost;
    search_results.emplace_back(a);

    // 自定义函数
    a.name = "CallFn";
    a.nameSub = "调用自定义函数";
    a.action = mn::code::searchItemAction::Fn;
    a.param_0 = "demo-call-fn";
    a.param_1 = _MN_Search_ItemAction_FN;
    --a.boost;
    search_results.emplace_back(a);

    // 自定义函数
    a.name = "CallFn";
    a.nameSub = "显示一个输入框";
    a.action = mn::code::searchItemAction::Fn;
    a.param_0 = "";
    a.param_1 = _MN_Search_ItemAction_InputBox;
    --a.boost;
    search_results.emplace_back(a);


    // 填充一点测试数据
    for (size_t i = 0; i < 100; i++) {
        mn::SEARCH_RESULT_ITEM a;
        a.name = ssp(std::string("aaa-") + std::to_string(i));
        a.boost = i;
        a.icon = "pkg:/img/plugin/_testImgRed.png";
        if (i == 98) {
            a.icon = "_testImgBlue.png";
        }
        if (i == 99) {
            a.iconBuf = (const unsigned char*)&_testImgBlack;
            a.iconBufLen = sizeof(_testImgBlack);
        }
        search_results.emplace_back(a);
    }

    // 返回
    return {
        .items = search_results.data(),
        .count = (unsigned int)search_results.size(),
    };
}


// 点击菜单项目时的回调
void _MN_Menu_Item_Callback(void* param_0, void* param_1, void* param_2) {
    
    switch (mn::code::menuType((unsigned int)param_0)) {

        case mn::code::menuType::Top:
        {
            if (param_1) {
                mn::MENU_ITEM* item = (mn::MENU_ITEM*)param_1;
                
                switch (item->idMenu) {

                    // demo-addCate
                    case 1001:
                    {
                        // 添加一个分类
                        auto idCate = mn::Api::AddCate({
                            .name = "demo-分类",
                            });

                        if (idCate) {
                            // 在新分类下添加一个 虚拟目录
                            auto idItem = mn::Api::AddItem({
                                .idCate = idCate,
                                .idParent = 0,
                                .flags = mn::ITEM_FLAGS::TypeFolder,
                                .name = "demo-folder",
                                });

                            // 在新分类下添加一个 项目
                            mn::Api::AddItem({
                                .idCate = idCate,
                                .idParent = 0,
                                .name = "demo-item",
                                .uri = "C:\\",
                                .t = "打开C盘",
                                });
                            mn::Api::AddItem({
                                .idCate = idCate,
                                .idParent = 0,
                                .flags = mn::ITEM_FLAGS::TypeUrl,
                                .name = "N25H-Note",
                                .uri = "https://t.arae.cc/",
                                });
                            mn::Api::AddItem({
                                .idCate = idCate,
                                .idParent = 0,
                                .flags = mn::ITEM_FLAGS::TypeUrl,
                                .name = "MayeNano",
                                .uri = "https://mayenano.arae.cc/",
                                });

                            if (idItem) {
                                // 在虚拟目录下添加一个 项目
                                mn::Api::AddItem({
                                    .idCate = idCate,
                                    .idParent = idItem,
                                    .name = "demo-item",
                                    });
                                // 在虚拟目录下添加 10个 空白占位
                                for (int i = 0; i < 10; i++) {
                                    mn::Api::AddItem({
                                        .idCate = idCate,
                                        .idParent = idItem,
                                        .flags = mn::ITEM_FLAGS::TypeNull,
                                        .name = "",
                                        });
                                }

                            }
                        }

                        break;
                    }

                    // demo-GetCurId
                    case 1002:
                    {
                        MessageBoxW(
                            (HWND)mn::Api::GetHwndMain(),
                            std::format(
                                L"当前分类ID: {}\n当前虚拟目录ID: {}",
                                mn::Api::GetCurCateId(),
                                mn::Api::GetCurVirtualFolderId()
                            ).c_str(),
                            L"", 0);
                        break;
                    }

                    // demo-GetCateList
                    case 1003:
                    {
                        unsigned int* data = Null;
                        unsigned int  count = Null;
                        
                        if (mn::Api::GetCateList(&data, &count)) {
                            std::cout << "GetCateList-count: " << count << std::endl;
                        
                            if (data) {
                        
                                for (unsigned int i = 0; i < count; ++i) {
                                    std::cout << "id: " << data[i] << std::endl;
                                }
                        
                                mn::Api::MemFree(data);
                                data = Null;
                            }
                        }
                        break;
                    }
                }



            }
            break;
        }
        
        case mn::code::menuType::Cate:
        case mn::code::menuType::Item:
        case mn::code::menuType::Search:
        case mn::code::menuType::TopQuick:
        {
            if (param_1) {
                mn::MENU_ITEM* item = (mn::MENU_ITEM*)param_1;
                MessageBoxA(
                    (HWND)mn::Api::GetHwndMain(),
                    std::format(
                        "idMenu: {}\nname: {}\nselected: {}\n-----------------------------\nparam_0: {}\nparam_1: {}\nparam_2: {}",
                        item->idMenu,
                        item->name,
                        item->selected,
                        (long long)param_0,
                        (long long)param_1,
                        (long long)param_2
                    ).c_str(),
                    "", 0);
            }
            break;
        }
    }
}


// 此函数用作事件通知
mn::_MN_RESULT _MN_Notify(mn::code::notify msg, void* param1, void* param2) {
    
    switch (msg) {
        
        // 插件事件-被载入
        case mn::code::notify::Load:
        {
            return Null;
        }
        
        // 插件事件-销毁(被禁用不会调用此事件)
        case mn::code::notify::Destroy:
        {
            return Null;
        }
        
        // 插件事件-被启用，当用户在 设置页 启用插件时，触发此事件
        case mn::code::notify::Enable:
        {
            return Null;
        }
        
        // 插件事件-被禁用，当用户在 设置页 禁用插件时，触发此事件
        case mn::code::notify::Disable:
        {
            return Null;
        }
        
        // 插件事件-打开选项，当用户点击选项，触发此事件
        case mn::code::notify::Open_Option:
        {
            return Null;
        }

        
        // 插件事件-搜索-初始化，插件类型为 mn::code::type::Search 时，触发此事件，并要求设置callback触发条件信息
        case mn::code::notify::InitType_Search:
        {
            auto info = (mn::_SEARCH_INFO*)param1;

            info->name = "Demo";
            info->desc = "Demo-Demo-搜索";

            info->icon = "demo.png";
            info->boost = 100;

            info->keys = "demo\0d \0d\0\0";
            info->regex = Null;
            info->fn = _MN_Search_Callback;
            info->fn_free = _MN_Search_Free_Callback;


            return True;
        }
        


        // 插件事件-菜单-释放上次创建时的缓存数据，触发此事件
        case mn::code::notify::Menu_Item_Free:
        {
            menu_item.clear();
            menu_list = {};
            return Null;
        }

        // 插件事件-菜单-创建时，触发此事件
        case mn::code::notify::Menu_Item_Create:
        {
           
            bool isAppend = false;

            mn::PFN_MENU_ITEM_CALLBACK fn = _MN_Menu_Item_Callback;

            switch (mn::code::menuType((unsigned int)param1)) {

                // 添加到分类菜单
                case mn::code::menuType::Cate:
                {

                    unsigned int idCate = (unsigned int)param2;

                    mn::CATE* item = mn::Api::GetCate(idCate);              // 获取当前菜单项目
                    if (!item) {
                        break;
                    }
                    printf("idCate: %u, name: %s\n",
                        item->id,
                        item->name
                    );
                    

                    mn::MENU_ITEM mitem{};

                    mitem = {};
                    mitem.idMenu = 104;
                    mitem.name = "demo-5";
                    mitem.fn = fn;
                    menu_item.emplace_back(mitem);

                    isAppend = true;
                    break;
                }

                // 添加到项目菜单
                case mn::code::menuType::Item:
                {
                    unsigned int idItem = (unsigned int)param2;

                    mn::ITEM* item = mn::Api::GetItem(idItem);              // 获取当前菜单项目
                    if (!item) {
                        break;
                    }
                    printf("idCate: %u, idItem: %u, idParent: %u, name: %s\n",
                        item->idCate,
                        item->id,
                        item->idParent,
                        item->name
                    );

                    // 项目类型：空白占位
                    if (item->flags & mn::ITEM_FLAGS::TypeNull) {
                        mn::MENU_ITEM mitem{};
                        mitem.idMenu = 999;
                        mitem.name = "demo-nullItem";
                        mitem.fn = fn;
                        menu_item.emplace_back(mitem);
                    }
                    // 其他项目类型
                    else {

                        mn::MENU_ITEM mitem{};
                        mitem.idMenu = 100;
                        mitem.name = "demo-1";
                        mitem.fn = fn;
                        menu_item.emplace_back(mitem);

                        mitem = {};
                        mitem.idMenu = 101;
                        mitem.name = "demo-2";
                        mitem.fn = fn;
                        menu_item.emplace_back(mitem);

                        mitem = {};
                        mitem.idMenu = 102;
                        mitem.name = "demo-3";
                        mitem.selected = true;
                        mitem.enabled = false;
                        mitem.fn = fn;
                        menu_item.emplace_back(mitem);

                        mitem = {};
                        mitem.idMenu = 103;
                        mitem.name = "demo-4";
                        mitem.selected = true;
                        mitem.fn = fn;
                        menu_item.emplace_back(mitem);
                    }

                    isAppend = true;
                    break;

                }

                // 添加到顶部主菜单
                case mn::code::menuType::Top:
                {
                    mn::MENU_ITEM mitem{};

                    mitem = {};
                    mitem.idMenu = 1001;
                    mitem.name = "demo-addCate";
                    mitem.fn = fn;
                    menu_item.emplace_back(mitem);

                    mitem = {};
                    mitem.idMenu = 1002;
                    mitem.name = "demo-GetCurId";
                    mitem.fn = fn;
                    menu_item.emplace_back(mitem);

                    mitem = {};
                    mitem.idMenu = 1003;
                    mitem.name = "demo-GetCateList";
                    mitem.fn = fn;
                    menu_item.emplace_back(mitem);



                    isAppend = true;
                    break;
                }

                // 添加到顶部主菜单
                case mn::code::menuType::TopQuick:
                {
                    mn::MENU_ITEM mitem{};
                    mitem.idMenu = 105;
                    mitem.name = "demo-6";
                    mitem.fn = fn;
                    menu_item.emplace_back(mitem);

                    isAppend = true;
                    break;
                }

                // 添加到顶部主菜单
                case mn::code::menuType::Search:
                {
                    mn::MENU_ITEM mitem{};
                    mitem.idMenu = 106;
                    mitem.name = "demo-7";
                    mitem.fn = fn;
                    menu_item.emplace_back(mitem);

                    isAppend = true;
                    break;
                }

            }


            if (isAppend) {

                menu_list = {
                    .items = menu_item.data(),
                    .count = (unsigned int)menu_item.size()
                };

                return (mn::_MN_RESULT)&menu_list;
            }


            return Null;
        }



    }


    return Null;
}




// 插件基本信息
__MN_PLUGIN_IN__ mn::_PLUGIN_INFO _MN_Info(void* fn, void* ctx) {

    mn::_MN_API_FN = (mn::PFN_API_FN)fn;
    mn::_MN_CTX = ctx;

    return {
        .sdk_version    = MN_SDK_VERSION,

        .name           = "Demo",
        .description    = "description",

        .version        = "1.0.0.1",
        .author         = "author",
        .email          = "email",
        .homepage       = "homepage",

        .type           = mn::code::type::Search,
        .fnNotify       = _MN_Notify,

    };

}



