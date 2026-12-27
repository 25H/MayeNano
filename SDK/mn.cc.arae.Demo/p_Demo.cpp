#include "SDK_MN.hpp"

#include <Windows.h>
#include <deque>
#include <vector>
#include <string>
#include <format>
#include <thread>
#include <iostream>




// 测试用图标
unsigned char _testImgBlack[] = {
    0x89, 0x50, 0x4E, 0x47, 0x0D, 0x0A, 0x1A, 0x0A, 0x00, 0x00, 0x00, 0x0D, 0x49, 0x48, 0x44,
    0x52, 0x00, 0x00, 0x00, 0x20, 0x00, 0x00, 0x00, 0x20, 0x01, 0x03, 0x00, 0x00, 0x00, 0x49,
    0xB4, 0xE8, 0xB7, 0x00, 0x00, 0x00, 0x06, 0x50, 0x4C, 0x54, 0x45, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0xA5, 0x67, 0xB9, 0xCF, 0x00, 0x00, 0x00, 0x01, 0x74, 0x52, 0x4E, 0x53, 0x00,
    0x40, 0xE6, 0xD8, 0x66, 0x00, 0x00, 0x00, 0x19, 0x49, 0x44, 0x41, 0x54, 0x08, 0xD7, 0x63,
    0xF8, 0xC3, 0xC0, 0x60, 0x8F, 0x9B, 0x20, 0x06, 0xB0, 0x3F, 0xC0, 0x43, 0x10, 0x06, 0xF8,
    0x5D, 0x00, 0x00, 0x5A, 0x19, 0x14, 0x2F, 0xD4, 0x17, 0x7F, 0x9C, 0x00, 0x00, 0x00, 0x00,
    0x49, 0x45, 0x4E, 0x44, 0xAE, 0x42, 0x60, 0x82
};





// 搜索ItemAction(执行自定义函数)
int _MN_Search_ItemAction_FN(unsigned int searchListId, const char* sid, const char* searchText, void* userData) {
    
    MessageBoxA(
        (HWND)mn::api::GetHwndMain(),
        std::format(
            "searchListId: {}\nsid: {}\nsearchText: {}\nuserData: {}",
            searchListId,
            sid,
            searchText,
            mn::toLong(userData)
        ).c_str(),
        "", 0);

    //return True;// 阻止关闭主窗口与搜索页面
    return Null;// 执行默认后续动作
}
int _MN_Search_ItemAction_Push(unsigned int searchListId, const char* sid, const char* searchText, void* userData) {

    MessageBoxA(
        (HWND)mn::api::GetHwndMain(),
        std::format(
            "searchListId: {}\nsid: {}\nsearchText: {}\nval: {}",
            searchListId,
            sid,
            searchText,
            mn::toLong(userData)
        ).c_str(),
        "", 0);

    return True;// 阻止关闭主窗口与搜索页面
}
int _MN_Search_ItemAction_InputBox(unsigned int searchListId, const char* sid, const char* searchText, void* userData) {

    mn::system::INPUT_BOX ib;
    ib.title = "inputBox:";
    ib.msg = "test";
    ib.initialText = "def";
    ib.parentHwnd = (void*)-1;

    std::string str(100, L'\0');
    bool b = mn::system::InputBoxU8(&ib, str.data(), str.size());

    MessageBoxA(
        (HWND)mn::api::GetHwndMain(),
        std::format(
            "in: {}\ntext: {}",
            (b ? "true" : "false"),
            str
        ).c_str(),
        "", 0);

    // 有输入则设置搜索框内容
    if (b) mn::search::SetSearchText(std::format("demo {}", str).c_str());

    return True;
}


// 搜索匹配回调函数：关键字匹配且搜索内容发生变化时触发
void _MN_Search_ExpandMatch(unsigned int searchListId, unsigned int eid, mn::search::EXPAND_MATCH_TYPE matchType, const char* searchText, const char* searchTextLow) {
    std::cout << "MN_Event: Search_ExpandMatch / searchListId: [" << searchListId << "" << "] eid: [" << eid << "" << "] matchType: [" << static_cast<unsigned int>(matchType) << "]  searchText: [" << searchText << "]  searchTextLow: [" << searchTextLow << "]" << std::endl;

    std::string tmp;
    unsigned int boost = 300;


    // 设置新key
    mn::search::PushResult({
        .boost = --boost,
        .name = "new key",
        .nameSub = "set key: demo new-key",
        .iconBuf = _testImgBlack,
        .iconBufLen = sizeof(_testImgBlack),
        .action = mn::search::ITEM_ACTION::NewKey,
        .action_string = "demo new-key",
        });
    
    // MayeNano版本号
    tmp = mn::api::GetVersionString();
    mn::search::PushResult({
        .sid = "sid/GetVersionString",
        .boost = --boost,
        .name = "GetVersion",
        .nameSub = tmp.data(),
        .iconBuf = _testImgBlack,
        .iconBufLen = sizeof(_testImgBlack),
        .action = mn::search::ITEM_ACTION::Nil,
        });

    // 自身Id
    tmp = mn::plugin::GetSelfId();
    mn::search::PushResult({
        .sid = "sid/GetSelfId",
        .boost = --boost,
        .name = "GetSelfId",
        .nameSub = tmp.data(),
        .iconBuf = _testImgBlack,
        .iconBufLen = sizeof(_testImgBlack),
        .action = mn::search::ITEM_ACTION::Nil,
        });

    // 自身目录
    tmp = mn::plugin::GetSelfDir();
    mn::search::PushResult({
        .boost = --boost,
        .name = "GetSelfDir",
        .nameSub = tmp.data(),
        .iconBuf = _testImgBlack,
        .iconBufLen = sizeof(_testImgBlack),
        .action = mn::search::ITEM_ACTION::Nil,
        });

    // 标题
    mn::search::PushResult({
        .boost = --boost,
        .flags = mn::search::ITEM_FLAGS::FlagItem_Title,
        .name = "自定义函数",
        });

    // 自定义函数
    mn::search::PushResult({
        .sid = "sid/x-01",
        .boost = --boost,
        .name = "CallFn",
        .nameSub = "调用自定义函数",
        .iconBuf = _testImgBlack,
        .iconBufLen = sizeof(_testImgBlack),
        .action = mn::search::ITEM_ACTION::Callback,
        .action_callback = _MN_Search_ItemAction_FN
        });

    // 自定义函数
    mn::search::PushResult({
        .sid = "sid/x-02",
        .boost = --boost,
        .name = "CallFn",
        .nameSub = "显示一个输入框",
        .iconBuf = _testImgBlack,
        .iconBufLen = sizeof(_testImgBlack),
        .action = mn::search::ITEM_ACTION::Callback,
        .action_callback = _MN_Search_ItemAction_InputBox
        });

    // 分隔线
    mn::search::PushResult({
        .boost = --boost,
        .flags = mn::search::ITEM_FLAGS::FlagItem_Divider,
        });

    // 仅名称
    mn::search::PushResult({
        .sid = "sid/x-03",
        .boost = --boost,
        .flags = mn::search::ITEM_FLAGS::FlagItem_NameWrap,
        .name = "Name only",
        .iconBuf = _testImgBlack,
        .iconBufLen = sizeof(_testImgBlack),
        });

    // 多行
    mn::search::PushResult({
        .sid = "sid/x-03",
        .boost = --boost,
        .flags = mn::search::ITEM_FLAGS::FlagItem_NameWrap,
        .name = "line-0\nline-1\nline-2\nline-3",
        .nameSub = "test",
        .iconBuf = _testImgBlack,
        .iconBufLen = sizeof(_testImgBlack),
        });
    
    // 标题+分隔线
    mn::search::PushResult({
        .boost = --boost,
        .flags = mn::search::ITEM_FLAGS::FlagItem_Divider,
        .name = "Divider",
        });


    std::vector<mn::search::ITEM> search_results;
    std::deque<std::string> search_string_pool;// 字符串池

    auto ssp = [&](const std::string& s) {
        return search_string_pool.emplace_back(s).c_str();
        };

    // 填充一点测试数据
    for (size_t i = 0; i < 100; i++) {

        mn::search::ITEM a;
        a.sid = ssp(std::string("sid/e-") + std::to_string(i));
        a.name = ssp(std::string("aaa-") + std::to_string(i));
        a.boost = i;
        a.icon = "pkg:/img/plugin/_testImgRed.png";
        if (i == 98) {
            a.icon = "_testImgBlue.png";
        }
        if (i == 99) {
            a.iconBuf = _testImgBlack;
            a.iconBufLen = sizeof(_testImgBlack);
        }

        a.action = mn::search::ITEM_ACTION::Nil;

        search_results.emplace_back(a);
    }

    mn::search::PushResultArray(search_results);



}


// 点击菜单项目时的回调
void _MN_MenuItemCallback(mn::menu::type type, mn::menu::ITEM* item, void* param) {

    switch (type) {

        case mn::menu::type::Top:
        {
            if (item) {

                switch (item->idMenu) {

                    // demo-AddCate
                    case 1001:
                    {
                        // 添加一个分类
                        auto idCate = mn::cate::Add({
                            .name = "demo-分类",
                            });

                        if (idCate) {
                            
                            // 在新分类下添加一个 虚拟目录
                            auto idItem = mn::item::Add({
                                .idCate = idCate,
                                .idParent = 0,
                                .flags = mn::item::FLAGS::TypeFolder,
                                .name = "demo-folder",
                                });

                            // 在新分类下添加一个 项目
                            mn::item::Add({
                                .idCate = idCate,
                                .idParent = 0,
                                .name = "demo-item",
                                .uri = "C:\\",
                                .t = "打开C盘",
                                });
                            mn::item::Add({
                                .idCate = idCate,
                                .idParent = 0,
                                .flags = mn::item::FLAGS::TypeUrl,
                                .name = "N25H-Note",
                                .uri = "https://t.arae.cc/",
                                });
                            mn::item::Add({
                                .idCate = idCate,
                                .idParent = 0,
                                .flags = mn::item::FLAGS::TypeUrl,
                                .name = "MayeNano",
                                .uri = "https://mayenano.arae.cc/",
                                });

                            if (idItem) {
                                // 在虚拟目录下添加一个 项目
                                mn::item::Add({
                                    .idCate = idCate,
                                    .idParent = idItem,
                                    .name = "demo-item",
                                    });
                                // 在虚拟目录下添加 10个 空白占位
                                for (int i = 0; i < 10; i++) {
                                    mn::item::Add({
                                        .idCate = idCate,
                                        .idParent = idItem,
                                        .flags = mn::item::FLAGS::TypeNull,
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
                            (HWND)mn::api::GetHwndMain(),
                            std::format(
                                L"当前分类ID: {}\n当前虚拟目录ID: {}",
                                mn::cate::GetCurId(),
                                mn::item::GetCurVirtualFolderId()
                            ).c_str(),
                            L"", 0);
                        break;
                    }

                    // demo-GetCateList
                    case 1003:
                    {
                        unsigned int* data = Null;
                        unsigned int  count = Null;

                        if (mn::cate::GetList(&data, &count)) {
                            std::cout << "GetCateList-count: " << count << std::endl;

                            if (data) {

                                for (unsigned int i = 0; i < count; ++i) {
                                    std::cout << "id: " << data[i] << std::endl;
                                }

                                mn::api::MemFree(data);
                                data = Null;
                            }
                        }

                        std::cout << "-------------------" << std::endl;

                        auto data2 = mn::cate::GetList();
                        for (auto& it : data2) {
                            std::cout << "id: " << it << std::endl;
                        }

                        break;
                    }

                    // demo-SearchResultPush
                    case 1004:
                    {
                        std::vector<mn::search::ITEM> sr;
                        std::deque<std::string> _srp;// 临时储存字符串

                        auto srp = [&](const std::string& s) ->const char* {
                            return _srp.emplace_back(s).c_str();
                            };

                        // ----------------------------------------------------------------------------------
                        // 逐条添加

                        mn::search::PushResult({
                            .sid = "sid-test-6",
                            .boost = 0,                                             //    搜索结果权重
                            .name = "demo-123",                                     // u8 名称
                            .nameSub = "demo-123;demo-123,demo-123,demo-123",       // u8 名称-二级
                            .icon = "_testImgBlue.png",                             //     图标(相对于插件目录)
                            .action = mn::search::ITEM_ACTION::Callback,            //     执行动作
                            .action_callback = _MN_Search_ItemAction_Push,
                            .action_callback_userData = (void*)10040,
                            });
                        mn::search::PushResult({
                            .boost = 0,                                             //    搜索结果权重
                            .name = "demo-456",                                     // u8 名称
                            .nameSub = "demo-456;demo-456,demo-456,demo-456",       // u8 名称-二级
                            .iconBuf = _testImgBlack,                               //     图标数据指针
                            .iconBufLen = sizeof(_testImgBlack),                    //     图标数据指针长度
                            .action = mn::search::ITEM_ACTION::Callback,            //     执行动作
                            .action_callback = _MN_Search_ItemAction_Push,
                            .action_callback_userData = (void*)10041,
                            });
                        mn::search::PushResult({
                            .boost = 0,                                             //    搜索结果权重
                            .name = "demo-789",                                     // u8 名称
                            .nameSub = "demo-789;demo-789,demo-789,demo-789",       // u8 名称-二级
                            .icon = "pkg:/img/plugin/_testImgRed.png",              //     图标(相对于插件目录)
                            .action = mn::search::ITEM_ACTION::Callback,            //     执行动作
                            .action_callback = _MN_Search_ItemAction_Push,
                            .action_callback_userData = (void*)10042,
                            });

                        // ----------------------------------------------------------------------------------
                        // 用作分隔
                        mn::search::PushResult({
                            .boost = 0,
                            .flags = mn::search::ITEM_FLAGS::FlagItem_Title,
                            .name = "Divider",
                            });

                        // ----------------------------------------------------------------------------------
                        // 批量添加
                        for (size_t i = 0; i < 100; i++) {
                            sr.push_back({
                                .sid = srp("sid-for-" + std::to_string(i)),
                                .boost = 0,                                             //    搜索结果权重
                                .name = srp("demo-" + std::to_string(i)),               // u8 名称
                                .nameSub = "demo-///////////********-----------",       // u8 名称-二级
                                .icon = "_testImgBlue.png",                             //     图标(相对于插件目录)
                                .action = mn::search::ITEM_ACTION::Callback,            //     执行动作
                                .action_callback = _MN_Search_ItemAction_Push,
                                .action_callback_userData = (void*)(10050+i),
                                });
                        }

                        //mn::search::PushResultArray(sr.data(), sr.size());
                        mn::search::PushResultArray(sr);




                        break;
                    }

                    // demo-plugin-Request
                    case 1005:
                    {
                        if (!mn::plugin::IsAvailable("mn.cc.arae.calc")) {
                            MessageBoxW((HWND)mn::api::GetHwndMain(), L"插件 \"mn.cc.arae.calc\" 未启用或未加载", L"", NULL);
                        }
                        else {
                            mn::system::INPUT_BOX ib;
                            ib.title = "Calc:";
                            ib.msg = "调用 \"mn.cc.arae.calc\" 插件计算";
                            ib.initialText = "10+15+1";
                            ib.parentHwnd = (void*)-1;

                            std::string str(100, L'\0');

                            if (!mn::system::InputBoxU8(&ib, str.data(), str.size())) {
                                MessageBoxW((HWND)mn::api::GetHwndMain(), L"取消输入", L"", NULL);
                            }
                            else {
                                double v = 0;
                                auto req = mn::plugin::Request("mn.cc.arae.calc", 100, &v, str.data());
                                if (!req.success) {
                                    MessageBoxW((HWND)mn::api::GetHwndMain(), L"请求失败", L"", NULL);
                                }
                                else {
                                    if (!req.value) {
                                        MessageBoxW((HWND)mn::api::GetHwndMain(), L"运算失败", L"", NULL);
                                    }
                                    else {
                                        MessageBoxW((HWND)mn::api::GetHwndMain(), std::format(L"结果: {}", v).c_str(), L"", NULL);
                                    }
                                }
                            }
                        }


                        break;
                    }

                    //
                    case 1006:
                    {


                        break;
                    }

                }


            }
            break;
        }

        case mn::menu::type::Cate:
        case mn::menu::type::Item:
        case mn::menu::type::CateBlankArea:
        case mn::menu::type::ItemBlankArea:
        case mn::menu::type::ItemBatch:
        case mn::menu::type::Search:
        case mn::menu::type::TopQuick:
        {
            if (item) {
                MessageBoxA(
                    (HWND)mn::api::GetHwndMain(),
                    std::format(
                        "idMenu: {}\nname: {}\nselected: {}\nuserData: {}\n-----------------------------\nparam_0: {}\nparam_1: {}\nparam_2: {}",
                        item->idMenu,
                        item->name,
                        item->selected,
                        (unsigned int)item->userData,
                        (long long)type,
                        (long long)item,
                        (long long)param
                    ).c_str(),
                    "", 0);
            }
            break;
        }
        case mn::menu::type::SearchPluginItem:
        {
            if (item) {
                MessageBoxA(
                    (HWND)mn::api::GetHwndMain(),
                    std::format(
                        "sid: {}\nidMenu: {}\nname: {}\nselected: {}userData: {}\n-----------------------------\nparam_0: {}\nparam_1: {}\nparam_2: {}",
                        (param ? (char*)param : ""),
                        item->idMenu,
                        item->name,
                        item->selected,
                        (unsigned int)item->userData,
                        (long long)type,
                        (long long)item,
                        (long long)param
                    ).c_str(),
                    "", 0);
            }
            break;
        }
        case mn::menu::type::SearchPluginExpand:
        {
            if (item) {
                MessageBoxA(
                    (HWND)mn::api::GetHwndMain(),
                    std::format(
                        "eid: {}\nidMenu: {}\nname: {}\nselected: {}userData: {}\n-----------------------------\nparam_0: {}\nparam_1: {}\nparam_2: {}",
                        mn::toUInt(param),
                        item->idMenu,
                        item->name,
                        item->selected,
                        (unsigned int)item->userData,
                        (long long)type,
                        (long long)item,
                        (long long)param
                    ).c_str(),
                    "", 0);
            }
            break;
        }
    }

}



void _MN_Event_LoadComplete() {
    //std::cout << "MN_Event: LoadComplete" << std::endl;
}
void _MN_Event_Enable(){
    //std::cout << "MN_Event: Enable" << std::endl;
}
void _MN_Event_Disable(){
    //std::cout << "MN_Event: Disable" << std::endl;
}
void _MN_Event_OpenOption(){
    std::cout << "MN_Event: OpenOption" << std::endl;

    // 打开自身设置页面
    mn::plugin::OpenSettingPage();
}

// 设置页面渲染
void _MN_Event_SettingsPageRender() {

    mn::control::setting::Title(0, "标题标题-1");
    mn::control::setting::Title(1, "标题标题-2");
    mn::control::setting::Title(2, "标题标题-3");
    mn::control::setting::Title(1, "标题标题-4");
    mn::control::setting::Title(0, "标题标题-5");


    static std::string buf(100, '\0'); // 仅共测试使用，生成环境请勿使用此方法

    if (mn::control::setting::Input({
        .indent = 0,
        .isRestart = false,
        .tip = "tiptip",

        .name = "Input1",
        .hint = "hint",

        .buf = buf.data(),
        .bufLen = static_cast<unsigned int>(buf.capacity() + 1),
        })) {
        std::cout << "input change: [" << buf << "]" << std::endl;
    }
    if (mn::control::setting::Input({
        .indent = 1,// 缩进一级
        .isRestart = true,
        .name = "Input2",
        .buf = buf.data(),
        .bufLen = static_cast<unsigned int>(buf.capacity() + 1),
        })) {
        std::cout << "input change: [" << buf << "]" << std::endl;
    }


    static bool v = false;// 仅共测试使用，生成环境请勿使用此方法
    if (mn::control::setting::Checkbox({
        .indent = 0,
        .isRestart = false,
        .tip = "tiptip",
        .name = "Checkbox",
        .v = &v
        })) {
        std::cout << "checkbox change: [" << (v ? "true" : "false") << "]" << std::endl;
    }

    static int selected_index = -1;// 仅共测试使用，生成环境请勿使用此方法
    if (mn::control::setting::Combo({
        .indent = 0,
        .isRestart = false,
        .tip = "tiptip",
        .name = "Combo1",
        },
        &selected_index,
        {
            "item-1",
            "item-2",
            "item-3",
            "item-4",
            "item-5",
        })) {
        std::cout << "combo change: [" << selected_index << "]" << std::endl;
    }

    if (mn::control::setting::Combo({
        .indent = 0,
        .isRestart = false,
        .tip = "tiptip",
        .name = "Combo2",
        },
        &selected_index,
        "item-11\0item-22\0item-33\0item-44\0item-55\0\0")) {
        std::cout << "combo change: [" << selected_index << "]" << std::endl;
    }


    static int current_val = 50;// 仅共测试使用，生成环境请勿使用此方法
    if (mn::control::setting::Slider({
        .indent = 0,
        .isRestart = false,
        .tip = "tiptip",
        .name = "Slider",
        .current_val = &current_val,
        .min = 0,
        .max = 100,
        .format = "%d",
        })) {
        std::cout << "slider change: [" << current_val << "]" << std::endl;
    }

    // -----------------------------------------------------------------------------------
    // 通用控件

    // 开启新行，以便绘制通用控件
    mn::control::setting::NewRow(0);

    if (mn::control::Button("Button##btn-1")) {
        std::cout << "click: btn-1" << std::endl;
    }
    mn::control::SameLine();
    if (mn::control::Button("Button2##btn-2")) {
        std::cout << "click: btn-2" << std::endl;
    }

    mn::control::setting::NewRow(1);
    mn::control::Button("Button##btn-3");
    mn::control::Button("Button2##btn-4");

    mn::control::setting::NewRow(0);
    mn::control::Text("abcd-123-abcd-123-abcd-123-abcd-123-abcd-123-abcd-123-abcd-123-abcd-123-abcd-123");
    mn::control::NewLine();
    mn::control::TextWrap("abcd-123-abcd-123-abcd-123-abcd-123-abcd-123-abcd-123-abcd-123-abcd-123-abcd-123");

    if (mn::control::Input("##Input", Null, buf.data(), static_cast<unsigned int>(buf.capacity() + 1))) {
        std::cout << "input change: [" << buf << "]" << std::endl;
    }

    static std::string bufml(200, '\0'); // 仅共测试使用，生成环境请勿使用此方法
    if (mn::control::InputMultiline("##InputMultiline", bufml.data(), static_cast<unsigned int>(bufml.capacity() + 1), 400, 100)) {
        std::cout << "InputMultiline change: [" << bufml << "]" << std::endl;
    }

    static unsigned int height = 100; // 仅共测试使用，生成环境请勿使用此方法
    if (mn::control::InputMultilineResize("##InputMultilineResize", bufml.data(), static_cast<unsigned int>(bufml.capacity() + 1), &height, 420, 0)) {
        std::cout << "InputMultiline change: [" << bufml << "]" << std::endl;
    }

    if (mn::control::Checkbox("Checkbox##cba", &v)) {
        std::cout << "checkbox change: [" << (v ? "true" : "false") << "]" << std::endl;
    }

    if (mn::control::Combo("##combo1", &selected_index,
        {
            "item-1",
            "item-2",
            "item-3",
            "item-4",
            "item-5",
        })) {
        std::cout << "combo change: [" << selected_index << "]" << std::endl;
    }
    if (mn::control::Combo("##combo2", &selected_index, "item-11\0item-22\0item-33\0item-44\0item-55\0\0")) {
        std::cout << "combo change: [" << selected_index << "]" << std::endl;
    }


    mn::control::setting::NewRow(0);
    mn::control::Dummy(0, 100);// 纵向占位100
    mn::control::Button("Button##btn-5", 120, 35);
    mn::control::SameLine();
    mn::control::Button("Button##btn-6", 120, 35);
}


// 菜单事件-菜单创建
bool _MN_Event_MenuCreate(bool isCleanup, mn::menu::type type, void* param, mn::menu::LIST* itemList) {
    //std::cout << "MN_Event: MenuCreate / isCleanup: [" << isCleanup << "] type: [" << static_cast<unsigned int>(type) << "] itemList: [" << itemList << "] " << std::endl;

    static std::string* name_1 = nullptr;           // 仅共测试使用，生成环境请勿使用此方法
    static std::vector<mn::menu::ITEM> menu_item;   // 仅共测试使用，生成环境请勿使用此方法

    // 释放数据
    if (isCleanup) {
        std::vector<mn::menu::ITEM>().swap(menu_item);
        if (name_1) {
            delete name_1;
        }
        return false;
    }

    name_1 = new std::string("demo-1");

    bool isAppend = false;

    mn::menu::PFN_ITEM_CALLBACK fn = _MN_MenuItemCallback;

    switch (type) {

        // 添加到 分类菜单
        case mn::menu::type::Cate:
        {

            unsigned int idCate = mn::toUInt(param);

            mn::cate::CATE* cate = mn::cate::Get(idCate);              // 获取当前菜单项目
            if (!cate) {
                break;
            }
            //std::cout << "idCate: [" << cate->id << "] name: [" << cate->name << "]" << std::endl;


            mn::menu::ITEM mitem{};

            mitem = {};
            mitem.idMenu = 104;
            mitem.name = "demo-5";
            mitem.fn = fn;
            mitem.userData = (void*)1040u;
            menu_item.emplace_back(mitem);

            mn::cate::Free(cate);

            isAppend = true;
            break;
        }

        // 添加到 项目菜单
        case mn::menu::type::Item:
        {
            unsigned int idItem = mn::toUInt(param);

            mn::item::ITEM* item = mn::item::Get(idItem);              // 获取当前菜单项目
            if (!item) {
                break;
            }

            //std::cout << "idCate: [" << item->idCate << "] idItem: [" << item->id << "] idParent: [" << item->idParent << "] name: [" << item->name << "]" << std::endl;


            // 项目类型：空白占位
            if (item->flags & mn::item::FLAGS::TypeNull) {
                mn::menu::ITEM mitem{};
                mitem.idMenu = 999;
                mitem.name = "demo-nullItem";
                mitem.fn = fn;
                mitem.userData = (void*)9990u;
                menu_item.emplace_back(mitem);
            }
            // 其他项目类型
            else {

                mn::menu::ITEM mitem{};
                mitem.idMenu = 100;
                mitem.name = name_1->c_str();
                mitem.fn = fn;
                mitem.userData = (void*)1000u;
                menu_item.emplace_back(mitem);

                mitem = {};
                mitem.idMenu = 101;
                mitem.name = "demo-2";
                mitem.fn = fn;
                mitem.userData = (void*)1001u;
                menu_item.emplace_back(mitem);

                mitem = {};
                mitem.idMenu = 102;
                mitem.name = "demo-3";
                mitem.selected = true;
                mitem.enabled = false;
                mitem.fn = fn;
                mitem.userData = (void*)1002u;
                menu_item.emplace_back(mitem);

                mitem = {};
                mitem.idMenu = 103;
                mitem.name = "demo-4";
                mitem.selected = true;
                mitem.fn = fn;
                mitem.userData = (void*)1003u;
                menu_item.emplace_back(mitem);


                mitem = {};
                mitem.fn = fn;
                mitem.userData = (void*)6789u;

                mitem.idMenu = 50000;
                mitem.idParentMenu = 100;
                mitem.name = "sub-demo-0";
                menu_item.emplace_back(mitem);

                mitem.idMenu = 50001;
                mitem.idParentMenu = 100;
                mitem.name = "sub-demo-1";
                menu_item.emplace_back(mitem);

                mitem.idMenu = 50002;
                mitem.idParentMenu = 100;
                mitem.name = "sub-demo-2";
                menu_item.emplace_back(mitem);

                mitem.idMenu = 50003;
                mitem.idParentMenu = 100;
                mitem.name = "sub-demo-3";
                menu_item.emplace_back(mitem);


                mitem.idMenu = 50004;
                mitem.idParentMenu = 50002;
                mitem.name = "sub-demo-4";
                menu_item.emplace_back(mitem);

                mitem.idMenu = 50005;
                mitem.idParentMenu = 50002;
                mitem.name = "sub-demo-5";
                menu_item.emplace_back(mitem);

                mitem.idMenu = 50006;
                mitem.idParentMenu = 50002;
                mitem.name = "sub-demo-6";
                menu_item.emplace_back(mitem);

                mitem.idMenu = 50007;
                mitem.idParentMenu = 50005;
                mitem.name = "sub-demo-7";
                menu_item.emplace_back(mitem);

                mitem.idMenu = 50008;
                mitem.idParentMenu = 50005;
                mitem.name = "sub-demo-7";
                menu_item.emplace_back(mitem);
            }


            mn::item::Free(item);

            isAppend = true;
            break;

        }

        // 添加到 分类菜单-空白区域
        case mn::menu::type::CateBlankArea:
        {
            mn::menu::ITEM mitem{};
            mitem.idMenu = 1040;
            mitem.name = "Cate-BlankArea";
            mitem.fn = fn;
            mitem.userData = (void*)10400u;
            menu_item.emplace_back(mitem);
            mitem={};
            mitem.idMenu = 1041;
            mitem.name = "Cate-BlankArea-1";
            mitem.fn = fn;
            mitem.userData = (void*)10410u;
            menu_item.emplace_back(mitem);

            isAppend = true;
            break;
        }

        // 添加到 项目菜单-空白区域
        case mn::menu::type::ItemBlankArea:
        {
            mn::menu::ITEM mitem{};
            mitem.idMenu = 1050;
            mitem.name = "Item-BlankArea";
            mitem.fn = fn;
            mitem.userData = (void*)10500u;
            menu_item.emplace_back(mitem);
            mitem={};
            mitem.idMenu = 1051;
            mitem.name = "Item-BlankArea-1";
            mitem.fn = fn;
            mitem.userData = (void*)10510u;
            menu_item.emplace_back(mitem);
            isAppend = true;
            break;
        }

        // 添加到 项目批量操作菜单
        case mn::menu::type::ItemBatch:
        {
            mn::menu::ITEM mitem{};
            mitem.idMenu = 1050;
            mitem.name = "Item-Batch";
            mitem.fn = fn;
            mitem.userData = (void*)10500u;
            menu_item.emplace_back(mitem);
            mitem={};
            mitem.idMenu = 1051;
            mitem.name = "Item-Batch-1";
            mitem.fn = fn;
            mitem.userData = (void*)10510u;
            menu_item.emplace_back(mitem);
            isAppend = true;
            break;
        }

        // 添加到 顶部主菜单
        case mn::menu::type::Top:
        {
            mn::menu::ITEM mitem{};

            mitem = {};
            mitem.idMenu = 1001;
            mitem.name = "demo-AddCate";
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

            mitem = {};
            mitem.idMenu = 1004;
            mitem.name = "demo-SearchResultPush";
            mitem.fn = fn;
            menu_item.emplace_back(mitem);

            mitem = {};
            mitem.idMenu = 1005;
            mitem.name = "demo-plugin-Request";
            mitem.fn = fn;
            menu_item.emplace_back(mitem);

            mitem = {};
            mitem.idMenu = 1006;
            mitem.name = "demo-plugin-111111111111111111111";
            mitem.fn = fn;
            menu_item.emplace_back(mitem);

            isAppend = true;
            break;
        }

        // 添加到 顶部快速设置菜单
        case mn::menu::type::TopQuick:
        {
            mn::menu::ITEM mitem{};
            mitem.idMenu = 105;
            mitem.name = "demo-6";
            mitem.fn = fn;
            mitem.userData = (void*)1050u;
            menu_item.emplace_back(mitem);

            isAppend = true;
            break;
        }

        // 添加到 搜索结果-常规项目菜单（非插件提供）
        case mn::menu::type::Search:
        {
            mn::menu::ITEM mitem{};
            mitem.idMenu = 106;
            mitem.name = "demo-7";
            mitem.fn = fn;
            mitem.userData = (void*)1060u;
            menu_item.emplace_back(mitem);

            isAppend = true;
            break;
        }
        
        // 添加到 搜索结果-插件项目菜单 (由 mn::search::PushResult/PushResultArray 创建的结果项目)
        case mn::menu::type::SearchPluginItem:
        {
            std::string sid = param ? mn::toConstCharPtr(param) : "";

            mn::menu::ITEM mitem{};

            if (sid == "global") {
                mitem.idMenu = 100;
                mitem.name = "demo-search-global";
                mitem.fn = fn;
                mitem.userData = (void*)1000u;
                menu_item.emplace_back(mitem);
            }
            else {
                mitem.idMenu = 101;
                mitem.name = "demo-search-0";
                mitem.fn = fn;
                mitem.userData = (void*)1010u;
                menu_item.emplace_back(mitem);

                if (param) {
                    std::string_view sid = (char*)param;
                    if (
                        sid == "sid/GetVersionString" ||
                        sid == "sid/GetSelfId") {

                        mitem = {};
                        mitem.idMenu = 102;
                        mitem.name = "demo-search-1";
                        mitem.fn = fn;
                        mitem.userData = (void*)1020u;
                        menu_item.emplace_back(mitem);
                    }
                }
            }
            


            isAppend = true;
            break;
        }
        
        // 添加到 搜索结果-插件拓展项 (由 mn::search::RegisterExpand 注册的搜索扩展项)
        case mn::menu::type::SearchPluginExpand:
        {
            //std::cout << "eid:" << mn::toUInt(param) << std::endl;

            mn::menu::ITEM mitem{};
            mitem.idMenu = 10;
            mitem.name = "demo-search-expand";
            mitem.fn = fn;
            mitem.userData = (void*)100u;
            menu_item.emplace_back(mitem);
            


            isAppend = true;
            break;
        }



    }


    if (isAppend) {

        itemList->items = menu_item.data();
        itemList->count = (unsigned int)menu_item.size();

        return true;
    }


    return false;

}

// 菜单事件-菜单即将打开
bool _MN_Event_MenuBeforeOpen(mn::menu::type type, void* param, long x, long y) {
    //std::cout << "MN_Event: MenuBeforeOpen / type: [" << static_cast<unsigned int>(type) << "] param: [" << param << "] x: [" << x << "] y: [" << y << "] " << std::endl;

    switch (type) {

        // 分类菜单
        case mn::menu::type::Cate:
        {
            break;
        }

        // 项目菜单
        case mn::menu::type::Item:
        {
            break;
        }

        // 分类菜单-空白区域
        case mn::menu::type::CateBlankArea:
        {
            break;
        }

        // 项目菜单-空白区域
        case mn::menu::type::ItemBlankArea:
        {
            break;
        }

        // 项目批量操作菜单
        case mn::menu::type::ItemBatch:
        {
            break;
        }


        // 顶部主菜单
        case mn::menu::type::Top:
        {
            break;
        }

        // 顶部快速设置菜单
        case mn::menu::type::TopQuick:
        {
            break;
        }


        // 搜索结果-常规项目菜单（非插件提供）
        case mn::menu::type::Search:
        {
            break;
        }

        // 搜索结果-插件项目菜单 (由 mn::search::PushResult/PushResultArray 创建的结果项目)
        case mn::menu::type::SearchPluginItem:
        {
            break;
        }

        // 搜索结果-插件拓展项 (由 mn::search::RegisterExpand 注册的搜索扩展项)
        case mn::menu::type::SearchPluginExpand:
        {
            break;
        }

    }

    return true;

}

// 搜索事件-搜索重新匹配
void _MN_Event_SearchRematch(unsigned int searchListId, const char* searchText, const char* searchTextLow) {
    std::cout << "MN_Event: SearchRematch / searchListId: [" << searchListId << "] searchText: [" << searchText << "] searchTextLow: [" << searchTextLow << "] " << std::endl;
    
    // 设置新key
    mn::search::PushResult({
        .sid = "global",
        //.boost = 0,
        .name = "_MN_Search_Rematch",
        .nameSub = "[全局搜索空间] 不管搜索关键词是什么都加入这条搜索结果",
        .iconBuf = _testImgBlack,
        .iconBufLen = sizeof(_testImgBlack),
        .action = mn::search::ITEM_ACTION::Nil,
        });
}

// 搜索事件-搜索结果选中项改变
void _MN_Event_SearchSelectedChanged(unsigned int searchListId, unsigned int eid, long idx, const char* sid) {
    //std::cout << "MN_Event: SearchSelectedChanged / searchListId: [" << searchListId << "] eid: [" << eid << "] idx: [" << idx << "" << "] sid: [" << sid << "]" << std::endl;
}

void _MN_Event_SearchWinOpen() {
    //std::cout << "MN_Event: SearchWinOpen" << std::endl;
}
void _MN_Event_SearchWinClose() {
    //std::cout << "MN_Event: SearchWinClose" << std::endl;
}

void _MN_Search_IndependentSpace(bool isEnter, unsigned int eid) {
    //std::cout << "MN_Event: Search_IndependentSpace / isEnter: [" << isEnter << "] eid: [" << eid << "]" << std::endl;
}


bool _MN_Cate_Operation_Changed(unsigned int idCate) {
    //std::cout << "MN_Event: Cate_Operation_Changed / idCate: [" << idCate << "]" << std::endl;
    return true;
}
bool _MN_Cate_Operation_Add(unsigned int idCate) {
    //std::cout << "MN_Event: Cate_Operation_Create / idCate: [" << idCate << "]" << std::endl;
    return true;
}
bool _MN_Cate_Operation_Remove(unsigned int idCate) {
    //std::cout << "MN_Event: Cate_Operation_Remove / idCate: [" << idCate << "]" << std::endl;
    return true;
}
bool _MN_Cate_Operation_Update(unsigned int idCate) {
    //std::cout << "MN_Event: Cate_Operation_Update / idCate: [" << idCate << "]" << std::endl;
    return true;
}
bool _MN_Cate_Operation_UserSort(unsigned int idCate) {
    //std::cout << "MN_Event: Cate_Operation_UserSort / idCate: [" << idCate << "]" << std::endl;
    return true;
}


bool _MN_Item_Operation_Run(unsigned int idCate, unsigned int idFolder, unsigned int idItem) {
    //std::cout << "MN_Event: Item_Operation_Run / idCate: [" << idCate << "] idFolder: [" << idFolder << "] idItem: [" << idItem << "]" << std::endl;
    return true;
}
bool _MN_Item_Operation_RunDone(unsigned int idCate, unsigned int idFolder, unsigned int idItem) {
    //std::cout << "MN_Event: Item_Operation_RunDone / idCate: [" << idCate << "] idFolder: [" << idFolder << "] idItem: [" << idItem << "]" << std::endl;
    return true;
}
bool _MN_Item_Operation_Add(unsigned int idCate, unsigned int idFolder, unsigned int idItem) {
    //std::cout << "MN_Event: Item_Operation_Add / idCate: [" << idCate << "] idFolder: [" << idFolder << "] idItem: [" << idItem << "]" << std::endl;
    return true;
}
bool _MN_Item_Operation_Remove(unsigned int idCate, unsigned int idFolder, unsigned int idItem) {
    //std::cout << "MN_Event: Item_Operation_Remove / idCate: [" << idCate << "] idFolder: [" << idFolder << "] idItem: [" << idItem << "]" << std::endl;
    return true;
}
bool _MN_Item_Operation_Update(unsigned int idCate, unsigned int idFolder, unsigned int idItem) {
    //std::cout << "MN_Event: Item_Operation_Update / idCate: [" << idCate << "] idFolder: [" << idFolder << "] idItem: [" << idItem << "]" << std::endl;
    return true;
}
bool _MN_Item_Operation_UserSort(unsigned int idCate, unsigned int idFolder, unsigned int idItem) {
    //std::cout << "MN_Event: Item_Operation_UserSort / idCate: [" << idCate << "] idFolder: [" << idFolder << "] idItem: [" << idItem << "]" << std::endl;
    return true;
}
bool _MN_Item_Move(unsigned int idCateNew, unsigned int idFolderNew, unsigned int idCateOld, unsigned int idFolderOld, unsigned int idItem) {
    //std::cout << "MN_Event: Item_Move / idCateNew: [" << idCateNew << "] idFolderNew: [" << idFolderNew << "] idCateOld: [" << idCateOld << "] idFolderOld: [" << idFolderOld << "] idItem: [" << idItem << "]" << std::endl;
    // return false;// 禁止移动
    return true;// 允许移动
}
bool _MN_Item_Copy(unsigned int idCateNew, unsigned int idFolderNew, unsigned int idCateOld, unsigned int idFolderOld, unsigned int idItem) {
    //std::cout << "MN_Event: Item_Copy / idCateNew: [" << idCateNew << "] idFolderNew: [" << idFolderNew << "] idCateOld: [" << idCateOld << "] idFolderOld: [" << idFolderOld << "] idItem: [" << idItem << "]" << std::endl;
    // return false;// 禁止复制
    return true;// 允许复制
}


void _MN_Event_WinMain_Show(){
    //std::cout << "MN_Event: WinMain_Show" << std::endl;
}
void _MN_Event_WinMain_Hide(){
    //std::cout << "MN_Event: WinMain_Hide" << std::endl;
}
void _MN_Event_WinMain_SetFocus(){
    //std::cout << "MN_Event: WinMain_SetFocus" << std::endl;
}
void _MN_Event_WinMain_KillFocus(){
    //std::cout << "MN_Event: WinMain_KillFocus" << std::endl;
}

void _MN_Event_WinMain_Move(const mn::RECT* rect) {
    //std::cout << "MN_Event: WinMain_Move / left:[" << rect->left << "] top:[" << rect->top << "] right:[" << rect->right << "] bottom:[" << rect->bottom << "]" << std::endl;
}
void _MN_Event_WinMain_Size(const mn::RECT* rect) {
    //std::cout << "MN_Event: WinMain_Size / left:[" << rect->left << "] top:[" << rect->top << "] right:[" << rect->right << "] bottom:[" << rect->bottom << "]" << std::endl;
}
void _MN_Event_WinMain_BeginMoveSize(const mn::RECT* rect) {
    //std::cout << "MN_Event: WinMain_BeginMoveSize / left:[" << rect->left << "] top:[" << rect->top << "] right:[" << rect->right << "] bottom:[" << rect->bottom << "]" << std::endl;
}
void _MN_Event_WinMain_EndMoveSize(const mn::RECT* rect) {
    //std::cout << "MN_Event: WinMain_EndMoveSize / left:[" << rect->left << "] top:[" << rect->top << "] right:[" << rect->right << "] bottom:[" << rect->bottom << "]" << std::endl;
}


void _MN_Load() {
    std::cout << "_MN_Load" << std::endl;

    

    // 订阅事件
    mn::event::Subscribe(mn::event::type::Plugin_LoadComplete, _MN_Event_LoadComplete);                     // 插件事件-所有插件加载完成
    mn::event::Subscribe(mn::event::type::Plugin_Enable, _MN_Event_Enable);                                 // 插件事件-被启用
    mn::event::Subscribe(mn::event::type::Plugin_Disable, _MN_Event_Disable);                               // 插件事件-被禁用
    mn::event::Subscribe(mn::event::type::Plugin_OpenOption, _MN_Event_OpenOption);                         // 插件事件-打开选项
    mn::event::Subscribe(mn::event::type::Plugin_SettingsPageRender, _MN_Event_SettingsPageRender);         // 插件事件-设置页面渲染

    mn::event::Subscribe(mn::event::type::Menu_BeforeOpen, _MN_Event_MenuBeforeOpen);                       // 菜单事件-菜单即将打开
    mn::event::Subscribe(mn::event::type::Menu_Create, _MN_Event_MenuCreate);                               // 菜单事件-菜单创建

    mn::event::Subscribe(mn::event::type::Search_Rematch, _MN_Event_SearchRematch);                         // 搜索事件-搜索重新匹配
    mn::event::Subscribe(mn::event::type::Search_SelectedChanged, _MN_Event_SearchSelectedChanged);         // 搜索事件-搜索结果选中项改变
    mn::event::Subscribe(mn::event::type::Search_WinOpen, _MN_Event_SearchWinOpen);                         // 搜索事件-搜索窗口打开后
    mn::event::Subscribe(mn::event::type::Search_WinClose, _MN_Event_SearchWinClose);                       // 搜索事件-搜索窗口即将关闭

    mn::event::Subscribe(mn::event::type::Search_IndependentSpace_Enter, _MN_Search_IndependentSpace);      // 搜索事件-进入独立搜索空间
    mn::event::Subscribe(mn::event::type::Search_IndependentSpace_Exit, _MN_Search_IndependentSpace);       // 搜索事件-退出独立搜索空间

    mn::event::Subscribe(mn::event::type::Cate_Changed, _MN_Cate_Operation_Changed);                        // 分类事件-切换
    mn::event::Subscribe(mn::event::type::Cate_Add, _MN_Cate_Operation_Add);                                // 分类事件-创建
    mn::event::Subscribe(mn::event::type::Cate_Remove, _MN_Cate_Operation_Remove);                          // 分类事件-删除
    mn::event::Subscribe(mn::event::type::Cate_Update, _MN_Cate_Operation_Update);                          // 分类事件-更新
    mn::event::Subscribe(mn::event::type::Cate_UserSort, _MN_Cate_Operation_UserSort);                      // 分类事件-排序

    mn::event::Subscribe(mn::event::type::Item_Run, _MN_Item_Operation_Run);                                // 项目事件-运行
    mn::event::Subscribe(mn::event::type::Item_RunDone, _MN_Item_Operation_RunDone);                        // 项目事件-运行完毕
    mn::event::Subscribe(mn::event::type::Item_Add, _MN_Item_Operation_Add);                                // 项目事件-添加
    mn::event::Subscribe(mn::event::type::Item_Remove, _MN_Item_Operation_Remove);                          // 项目事件-删除
    mn::event::Subscribe(mn::event::type::Item_Update, _MN_Item_Operation_Update);                          // 项目事件-更新
    mn::event::Subscribe(mn::event::type::Item_UserSort, _MN_Item_Operation_UserSort);                      // 项目事件-排序
    mn::event::Subscribe(mn::event::type::Item_Move, _MN_Item_Move);                                        // 项目事件-即将移动
    mn::event::Subscribe(mn::event::type::Item_Copy, _MN_Item_Copy);                                        // 项目事件-即将复制

    
    mn::event::Subscribe(mn::event::type::WinMain_Show, _MN_Event_WinMain_Show);                            // 主窗口事件-显示
    mn::event::Subscribe(mn::event::type::WinMain_Hide, _MN_Event_WinMain_Hide);                            // 主窗口事件-隐藏
    mn::event::Subscribe(mn::event::type::WinMain_SetFocus, _MN_Event_WinMain_SetFocus);                    // 主窗口事件-获得焦点
    mn::event::Subscribe(mn::event::type::WinMain_KillFocus, _MN_Event_WinMain_KillFocus);                  // 主窗口事件-失去焦点

    mn::event::Subscribe(mn::event::type::WinMain_Move, _MN_Event_WinMain_Move);                            // 主窗口事件-位置改变
    mn::event::Subscribe(mn::event::type::WinMain_Size, _MN_Event_WinMain_Size);                            // 主窗口事件-尺寸改变
    mn::event::Subscribe(mn::event::type::WinMain_BeginMoveSize, _MN_Event_WinMain_BeginMoveSize);          // 主窗口事件-位置与尺寸即将改变
    mn::event::Subscribe(mn::event::type::WinMain_EndMoveSize, _MN_Event_WinMain_EndMoveSize);              // 主窗口事件-位置与尺寸结束改变




    // 搜索扩展项数量不限，以下代码仅作为配置示例
    mn::search::RegisterExpand({
        .eid = 667,
        .boost = 100,                           //    搜索结果权重(用于排序，数值越大越靠前)
        .name = "name",                         // u8 名称
        .desc = "desc",                         // u8 描述
        .hint = "demo hint test....",           // u8 输入框默认提示
        .icon = "_testImgBlue.png",             //    图标(相对于插件目录)
        //.iconBuf = _testImgBlack,
        //.iconBufLen = sizeof(_testImgBlack),
        .keys = "demo\0d \0d\0\0",              // u8 关键字[以 \0 作为分隔 \0\0 作为结束符](可选，keys与regex必须保证设置其中一个)
        .regex = Null,                          //    正则匹配(可选，keys与regex必须保证设置其中一个)
        .isRegexFullMatch = false,              //    正则匹配匹配模式，true=全文精准匹配，false=搜索子串匹配，
        .fnMatch = _MN_Search_ExpandMatch,      //    搜索匹配回调函数：关键字匹配且搜索内容发生变化时触发
        });
    

    // Demo 通过WinApi快捷键 Alt+Z 控制主窗口显示或隐藏
    std::thread([]() {

        RegisterHotKey(nullptr, 1001, MOD_ALT | MOD_NOREPEAT, 'Z');
        RegisterHotKey(nullptr, 1002, MOD_ALT | MOD_NOREPEAT, 'A');

        RegisterHotKey(nullptr, 1051, MOD_ALT | MOD_NOREPEAT, 'q');
        RegisterHotKey(nullptr, 1052, MOD_ALT | MOD_NOREPEAT, 'w');
        RegisterHotKey(nullptr, 1053, MOD_ALT | MOD_NOREPEAT, 'e');

        MSG msg;
        while (GetMessage(&msg, nullptr, 0, 0) > 0) {
            if (msg.message == WM_HOTKEY) {
                if (msg.wParam == 1001) {
                    // 快捷键触发
                    if (mn::api::IsMainWindowVisible()) {
                        mn::api::HideMainWindow();
                    }
                    else {
                        mn::api::ShowMainWindow();
                    }
                }

                if (msg.wParam == 1002) {
                    //
                }

                if (msg.wParam == 1051) {
                    mn::search::RemoveResult("1");
                }
                if (msg.wParam == 1052) {
                    mn::search::RemoveResult("2");
                }
                if (msg.wParam == 1053) {
                    mn::search::RemoveResult("3");
                }

            }
        }

        }).detach();


}

void _MN_Destroy() {
    std::cout << "_MN_Destroy" << std::endl;
}


// 插件基本信息
//
// 此函数仅用于初始化 SDK 接口上下文并返回插件信息。
// [!] 禁止执行任何其他操作，包括但不限于插件初始化、资源分配及事件注册。
// 
// @return 插件基本信息，具体字段请参考 mn::PLUGIN_INFO。
MN_PLUGIN_EXPORT mn::PLUGIN_INFO _MN_PLUGIN_INFO(void* fn, void* ctx) {

    mn::_MN_API_FN = (mn::PFN_API)fn;
    mn::_MN_CTX = ctx;

    return {
        .sdk_version    = MN_SDK_VERSION,

        .name           = "Demo",
        .description    = "本插件仅用于 SDK 功能演示，请勿在生产环境中使用",

        .version        = "1.0.0.1",
        .author         = "author",
        .email          = "email",
        .homepage       = "homepage",

        .fnLoad         = _MN_Load,
        .fnDestroy      = _MN_Destroy,

    };

}



