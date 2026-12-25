// xdesk's words through base's i18n (luban.i18n): the desktop's text is its English, each word it
// shows has its Chinese, and the catalogues check clean.
import luban.testkit;
import std;
import luban.i18n;
import xdesk.words;

import mcpplibs.mtest;

using namespace mcpplibs::mtest;
namespace cap = luban::testkit::cap;
namespace fs = std::filesystem;

UTest XdeskWords__EveryWordTheDesktopShowsHasItsChineseAndTheCataloguesCheckClean{"XdeskWords.EveryWordTheDesktopShowsHasItsChineseAndTheCataloguesCheckClean", tag{"desktop"}, tag{"luban"}, tag{"area:luban"}, clause{"XDESK-WORDS"}, [] {
    xdesk::words::register_words();
    expect(static_cast<bool>(luban::i18n::check("xdesk").empty())) << luban::i18n::check("xdesk").front();
    // Every literal the desktop gives luban::i18n::tr or trf, in its Chinese table.
    std::set<std::string, std::less<>> zh;
    for (const auto& e : luban::i18n::catalogue("xdesk", "zh")) zh.emplace(e.key);
    const std::regex call(R"re(luban::i18n::trf?\(\s*"((?:[^"\\]|\\.)*)")re");
    std::vector<std::string> missing;
    const auto root = fs::current_path();
    expect(fatal(static_cast<bool>(fs::exists(root / "modules" / "compositor")))) << "run from the repository's root";
    for (const auto& e : fs::recursive_directory_iterator(root)) {
        const auto top = *e.path().lexically_relative(root).begin();
        if (top == "tests" || top == "target" || top == ".git") continue;
        if (!e.is_regular_file() || (e.path().extension() != ".cpp" && e.path().extension() != ".cppm")) continue;
        std::ifstream in(e.path());
        const std::string text((std::istreambuf_iterator<char>(in)), {});
        for (auto it = std::sregex_iterator(text.begin(), text.end(), call); it != std::sregex_iterator(); ++it) {
            std::string key = (*it)[1].str();
            // The source's escapes, as the compiler reads them.
            for (std::size_t k = 0; (k = key.find("\\n", k)) != std::string::npos;) key.replace(k, 2, "\n");
            for (std::size_t k = 0; (k = key.find("\\\""), k) != std::string::npos;) key.replace(k, 2, "\"");
            if (!zh.contains(key)) missing.push_back(std::format("{}: {}", e.path().filename().string(), key));
        }
    }
    expect(static_cast<bool>(missing.empty())) << missing.size() << " without Chinese, the first: " << missing.front();
    // The language: Chinese read as Chinese, English as itself.
    luban::i18n::set_language("zh-CN");
    expect(static_cast<bool>(xdesk::words::chinese()));
    expect(eq(luban::i18n::tr("Apps"), "应用"));
    expect(eq(luban::i18n::trf("Workspace {}", 3), "工作区 3"));
    luban::i18n::set_language("en");
    expect(!static_cast<bool>(xdesk::words::chinese()));
    expect(eq(luban::i18n::tr("Apps"), "Apps"));
    luban::i18n::set_language("");
}};
