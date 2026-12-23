#include "../src/core/Deco.hpp"
#include "../src/ai/Brain.hpp"
#include "../src/ai/Taste.hpp"

#include <cstdio>
#include <set>
#include <tuple>

static int failures = 0;
#define CHECK(x) do { if (!(x)) { std::printf("FAIL %d: %s\n", __LINE__, #x); ++failures; } } while (0)

using namespace deco;

static int count(Plan const& p, Role r) {
    int n = 0;
    for (auto const& i : p.items) n += i.role == r;
    return n;
}

static bool same(Plan const& a, Plan const& b) {
    if (a.items.size() != b.items.size()) return false;
    for (size_t i = 0; i < a.items.size(); ++i) {
        auto const& x = a.items[i];
        auto const& y = b.items[i];
        if (x.objectId != y.objectId || x.x != y.x || x.y != y.y || !(x.color == y.color)) return false;
    }
    return true;
}

int main() {
    CHECK(styles().size() == 20);
    std::set<std::string> ids;
    for (auto const& s : styles()) ids.insert(s.id);
    CHECK(ids.size() == 20);

    // Loi cua v1.0: khop chuoi con.
    CHECK(!parsePrompt("don gian").hasColor);
    CHECK(parsePrompt("toi gian").scaleMul == 1.f);
    CHECK(!parsePrompt("lan toa").hasColor);

    auto p = parsePrompt("Ocean xanh lam, Glow nhẹ");
    CHECK(p.styleId == "ocean");
    CHECK(p.hasColor && p.color.b == 255);
    CHECK(p.glowMul < 1.f);
    CHECK(parsePrompt("BĂNG phát sáng").styleId == "ice");
    CHECK(parsePrompt("Đáy biển").styleId == "deep-ocean");
    CHECK(parsePrompt("Đáy biển").intensityMul == 1.f);
    CHECK(parsePrompt("lửa dày").intensityMul > 1.f);
    CHECK(parsePrompt("núi lửa").styleId == "volcano");
    CHECK(parsePrompt("\xff\xfe\xc3").styleId.empty());   // UTF-8 hong khong crash

    std::vector<Target> wall;
    for (int x = 0; x < 40; ++x)
        for (int y = 0; y < 5; ++y) wall.push_back({ x * 30.f, y * 30.f, 1.f, 0.f });

    Options o;
    o.seed = 42;
    auto plan = makePlan(wall, o);
    CHECK(same(plan, makePlan(wall, o)));
    o.seed = 43;
    CHECK(!same(plan, makePlan(wall, o)));
    CHECK(count(plan, Role::Core) == 200);
    // Tuong 40x5: chi canh ngoai co vien, hang tren co vach.
    CHECK(count(plan, Role::Edge) == 40 + 40 + 5 + 5);
    CHECK(count(plan, Role::Frame) == 80);
    CHECK(count(plan, Role::Background) > 0);

    // So kenh mau can dung phai nho.
    std::set<std::tuple<int, int, int, int, bool>> channels;
    for (auto const& i : plan.items)
        channels.insert({ i.color.r, i.color.g, i.color.b, (int)(i.opacity * 10 + .5f), i.blending });
    CHECK(channels.size() <= 24);
    std::printf("200 block, 55%%: %zu object, %zu kenh mau\n", plan.items.size(), channels.size());

    Options off = o;
    off.glow = off.background = off.effects = off.frame = off.structure = false;
    CHECK(makePlan(wall, off).items.size() == 200);

    Options zero = o;
    zero.intensity = 0;
    zero.prompt = "nhieu";
    zero.structure = false;
    zero.frame = false;
    CHECK(makePlan(wall, zero).items.size() == 200);

    Options capped = o;
    capped.maxObjects = 250;
    auto c = makePlan(wall, capped);
    CHECK(c.items.size() == 250 && c.trimmed > 0 && count(c, Role::Core) == 200);

    Options raw = o;
    raw.optimize = false;
    CHECK(makePlan(wall, raw).items.size() > makePlan(wall, o).items.size());

    std::vector<Target> stacked(5, Target{});
    CHECK(count(makePlan(stacked, o), Role::Core) == 1);

    std::vector<Target> spike { { 0, 0, 1, 180, Kind::Spike, 30, 30 } };
    auto sp = makePlan(spike, o);
    CHECK(count(sp, Role::Edge) == 2 && count(sp, Role::Core) == 0);
    CHECK(makePlan({}, o).items.empty());

    Options mixed = o;
    mixed.styleId = "ocean";
    mixed.mixStyleId = "hell";
    mixed.mixPercent = 50;
    CHECK(makePlan(wall, mixed).styleName == "Ocean + Hell");

    for (auto const& s : styles()) {
        Options each = o;
        each.styleId = s.id;
        each.intensity = 100;
        CHECK(!makePlan(wall, each).items.empty());
    }

    // Mang no-ron: cau khong co tu khoa cua luat.
    CHECK(parsePrompt("san ho va ca heo").styleId.empty());
    CHECK(ai::understand("san hô và cá heo").styleId == "ocean");
    CHECK(ai::understand("bánh răng và ống dẫn").styleId == "industrial");
    CHECK(ai::understand("").styleId.empty());
    CHECK(ai::understand("\xff\xfe").styleId.empty());
    char const* held[][2] = {
        {"cho mình cảnh có san hô và cá","ocean"}, {"muốn nhìn như đang lặn dưới biển","ocean"}, {"hoa đào rơi lãng mạn","sakura"},
        {"game xèng ngày xưa","retro"}, {"phố đêm đầy đèn neon","cyberpunk"}, {"nơi quỷ sinh sống","hell"}, {"bay giữa các vì sao","space"},
        {"khu rừng rậm rạp","nature"}, {"xứ sở tuyết trắng","ice"}, {"càng đơn giản càng tốt","minimalist"}, {"ngôi đền bỏ hoang từ xa xưa","ancient"},
        {"bên trong máy tính","technology"}, {"trên chín tầng mây cùng thiên thần","heaven"}, {"dung nham sôi sục","volcano"},
        {"xưởng máy đầy bánh răng","industrial"}, {"dưới vực biển tối đen có sứa","deep-ocean"}, {"vương quốc phù thủy","fantasy"},
        {"chỉ hai màu đen và trắng","monochrome"}, {"frozen mountain","ice"}, {"spaceship among planets","space"},
        {"lost temple in egypt","ancient"}, {"magic forest of wizards","fantasy"} };
    int rules = 0, both = 0;
    for (auto& h : held) {
        rules += parsePrompt(h[0]).styleId == h[1];
        both += ai::understand(h[0]).styleId == h[1];
    }
    std::printf("Hieu cau: chi tu khoa %d/22, them mang %d/22\n", rules, both);
    CHECK(both > rules);

    // Hoc so thich: giu hell, bo ocean.
    ai::Taste taste;
    Options like = o, dislike = o;
    like.styleId = "hell";
    dislike.styleId = "ocean";
    for (int i = 0; i < 30; ++i) { taste.learn(like, true); taste.learn(dislike, false); }
    CHECK(taste.score(like) > .8f && taste.score(dislike) < .2f);
    int hell = 0;
    for (uint32_t s = 1; s <= 100; ++s) hell += taste.suggest(o, s, false).styleId == "hell";
    CHECK(hell > 60);
    Options noGlow = o;
    noGlow.glow = false;
    CHECK(!taste.suggest(noGlow, 5, true).glow && taste.suggest(noGlow, 5, true).styleId == o.styleId);
    ai::Taste copy;
    copy.load(taste.save());
    CHECK(copy.score(like) > .8f && copy.samples() == 60);
    copy.load("rac");
    CHECK(copy.samples() == 60);

    std::printf("%s\n", failures ? "CO LOI" : "OK");
    return failures != 0;
}
