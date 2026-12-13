// docs/generated/xdesk-keys*.md are the desktop's own table (`xdesk --keys-markdown`, design
// 2026-10-20 §12.4): what a person reads is what the desktop answers to. XDESK_KEYS_WRITE=1
// writes them again.
import std;
import mcpplibs.mtest;
import luban.testkit;

using namespace mcpplibs::mtest;
namespace tk = luban::testkit;
namespace fs = std::filesystem;

namespace {

// The xdesk this repository built (target/**/bin/xdesk-app/xdesk, the newest), or XDESK_BIN.
std::optional<fs::path> xdesk_binary() {
    if (const char* forced = std::getenv("XDESK_BIN"); forced && *forced) return fs::path(forced);
    std::optional<fs::path> best;
    std::error_code ec;
    const auto target = fs::current_path() / "target";
    if (!fs::is_directory(target, ec)) return std::nullopt;
    for (auto it = fs::recursive_directory_iterator(target, fs::directory_options::skip_permission_denied, ec);
         it != fs::recursive_directory_iterator(); it.increment(ec)) {
        if (ec) break;
        const auto& p = it->path();
        if (p.filename() != "xdesk" || p.parent_path().filename() != "xdesk-app" || !it->is_regular_file(ec)) continue;
        if (!best || fs::last_write_time(p, ec) > fs::last_write_time(*best, ec)) best = p;
    }
    return best;
}

}  // namespace

E2E Keys__TheDocumentIsTheDesktopsOwnTable{"Keys.TheDocumentIsTheDesktopsOwnTable", tag{"desktop"}, clause{"XDESK-KEYS"}, only{mcpplibs::mtest::platform::linux}, [] {
    const auto xdesk = xdesk_binary();
    if (!xdesk) skip((std::ostringstream{} << "no xdesk built (mcpp build -p xdesk-app, or XDESK_BIN)").str());
    for (const auto zh : {false, true}) {
        tk::RunOptions o;
        o.argv = {xdesk->string(), "--keys-markdown", zh ? "zh" : "en"};
        const auto r = tk::run(o);
        expect(fatal(eq(r.exit_code, 0))) << r.transcript();
        const auto doc = zh ? std::string("# xdesk 的快捷键\n\n<!-- 由 `xdesk --keys-markdown zh` 生成，请勿手改。键位测试在 XDESK_KEYS_WRITE=1 时重写它。 -->\n\n")
                            : std::string("# xdesk's keys\n\n<!-- Generated from `xdesk --keys-markdown en`; do not edit by hand. The keys test rewrites it with XDESK_KEYS_WRITE=1. -->\n\n");
        const auto file = fs::current_path() / "docs" / "generated" / (zh ? "xdesk-keys.zh.md" : "xdesk-keys.md");
        if (const char* w = std::getenv("XDESK_KEYS_WRITE"); w && std::string_view(w) == "1") tk::write_file(file, doc + r.out);
        expect(eq(tk::read_file(file), doc + r.out)) << file << " is not the desktop's table: XDESK_KEYS_WRITE=1 writes it again";
    }
}};
