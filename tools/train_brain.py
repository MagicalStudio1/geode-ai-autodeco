"""Huan luyen mang no-ron nho doc y tuong trang tri. Chay: python3 tools/train_brain.py
Du lieu la cau tong hop (khong co du lieu nguoi dung). Ghi ra src/ai/Weights.inc"""
import random, unicodedata, pathlib
import numpy as np

DIM, HID = 768, 48
random.seed(1); rng = np.random.default_rng(1)

# Thu tu phai giong deco::styles()
STYLES = {
 "ocean": "đại dương|biển xanh|san hô|cá heo|bong bóng nước|sóng biển|dưới nước|rạn san hô|ocean|underwater|coral|sea waves",
 "sakura": "hoa anh đào|cánh hoa|mùa xuân nhật bản|đền nhật|hoa nở|sakura|cherry blossom|petals|japanese spring",
 "retro": "arcade|pixel cổ điển|game thùng|8 bit|thập niên 80|máy điện tử cũ|retro|old school pixel",
 "cyberpunk": "thành phố tương lai|biển hiệu neon|hacker|đô thị ban đêm|người máy đường phố|cyberpunk|neon city|future city",
 "hell": "địa ngục|ác quỷ|quỷ dữ|âm phủ|máu và lửa|đầu lâu|hell|demon|inferno|underworld",
 "space": "vũ trụ|hành tinh|ngôi sao|tinh vân|thiên hà|phi thuyền|space|galaxy|planets|stars|cosmos|nebula",
 "nature": "rừng cây|thiên nhiên|dây leo|rêu phong|lá xanh|khu vườn|cỏ cây|nature|forest|jungle|garden|leaves",
 "ice": "băng giá|tuyết rơi|mùa đông|đóng băng|bắc cực|lạnh lẽo|ice|snow|frozen|winter|arctic",
 "minimalist": "tối giản|đơn giản|sạch sẽ|gọn gàng|thoáng đãng|ít chi tiết|minimalist|clean simple|plain",
 "extreme-glow": "phát sáng cực mạnh|chói lóa|glow mạnh|rực sáng khắp nơi|siêu sáng|extreme glow|super bright|blinding light",
 "ancient": "cổ đại|phế tích|đền đá cổ|kim tự tháp|ai cập|di tích|cột đá|ancient|ruins|temple|pyramid",
 "technology": "công nghệ|mạch điện|vi mạch|máy tính|bảng điều khiển|dữ liệu số|technology|circuit|computer chip|digital",
 "heaven": "thiên đường|thiên thần|mây trời|cổng trời|thần thánh|heaven|angel|clouds|holy|divine",
 "volcano": "núi lửa|dung nham|phun trào|đá nóng chảy|tro bụi nóng|volcano|lava|magma|eruption",
 "abstract": "trừu tượng|hình học tự do|nghệ thuật hiện đại|họa tiết ngẫu hứng|abstract|geometric art",
 "industrial": "nhà máy|công nghiệp|bánh răng|ống dẫn|kim loại gỉ|xưởng sắt|industrial|factory|gears|pipes|metal",
 "vaporwave": "vaporwave|hoàng hôn neon|cây cọ hoàng hôn|lưới hồng tím|hoài niệm synthwave|synthwave|sunset grid",
 "deep-ocean": "đáy biển sâu|vực thẳm dưới biển|sứa phát sáng|biển sâu tối|sinh vật biển sâu|deep ocean|abyss|jellyfish|deep sea",
 "fantasy": "huyền ảo|phép thuật|pha lê ma thuật|lâu đài cổ tích|tiên cảnh|phù thủy|fantasy|magic|crystal castle|wizard",
 "monochrome": "đơn sắc|đen trắng|trắng đen|không màu|thang xám|monochrome|black and white|grayscale",
}
COLORS = ["xanh lá|green|màu lục", "xanh lam|xanh dương|blue", "xanh ngọc|cyan|turquoise", "đỏ|red|đỏ tươi",
          "vàng|yellow|gold", "tím|purple|violet", "hồng|pink", "cam|orange", "trắng|white"]
LEVEL = ["ít|nhẹ nhàng ít thôi|thưa|vừa đủ thưa|less|sparse|few details", "nhiều|dày đặc|thật rậm|chi tiết dày|phức tạp|more|dense|lots of detail"]
GLOW = ["glow nhẹ|sáng dịu|ít sáng|mờ thôi|soft glow|dim", "phát sáng mạnh|sáng rực|glow nhiều|lung linh|bright glow|shiny"]
SIZE = "to|to lớn|khổng lồ|kích thước lớn|big|huge|giant"
FILL = ["", "", "làm", "cho mình", "trang trí", "kiểu", "phong cách", "chủ đề", "deco", "tôi muốn", "với", "theo", "level", "make", "style", "please", "nhé", "đi"]

def normalize(s):
    s = s.lower().replace("đ", "d")
    s = unicodedata.normalize("NFD", s)
    s = "".join(c for c in s if not unicodedata.combining(c))
    return " ".join("".join(c if c.isascii() and c.isalnum() else " " for c in s).split())

def fnv(s):
    h = 2166136261
    for b in s.encode(): h = ((h ^ b) * 16777619) & 0xffffffff
    return h

def features(text):
    x = np.zeros(DIM, np.float32)
    words = normalize(text).split()
    grams = []
    for i, w in enumerate(words):
        grams.append("w:" + w)
        if i: grams.append("b:" + words[i-1] + " " + w)
        p = "^" + w + "$"
        grams += [p[j:j+3] for j in range(len(p) - 2)]
    for g in grams: x[fnv(g) % DIM] += 1
    n = np.linalg.norm(x)
    return x / n if n else x

def typo(s):
    if len(s) < 5 or random.random() > .15: return s
    i = random.randrange(1, len(s) - 1)
    return s[:i] + (s[i+1:] if random.random() < .5 else s[i] + s[i:])

SLOTS = [21, 10, 3, 3, 2]   # style, color, level, glow, size
def sample():
    y = [0, 0, 0, 0, 0]; parts = []
    if random.random() < .82:
        k = random.randrange(20); y[0] = k + 1
        parts += random.sample(list(STYLES.values())[k].split("|"), random.choice([1, 1, 1, 2]))
    if random.random() < .35:
        k = random.randrange(9); y[1] = k + 1
        w = random.choice(COLORS[k].split("|")); parts.append(random.choice(["màu ", "tone ", "", ""]) + w)
    if random.random() < .25:
        k = random.randrange(2); y[2] = k + 1; parts.append(random.choice(LEVEL[k].split("|")))
    if random.random() < .25:
        k = random.randrange(2); y[3] = k + 1; parts.append(random.choice(GLOW[k].split("|")))
    if random.random() < .12:
        y[4] = 1; parts.append(random.choice(SIZE.split("|")))
    random.shuffle(parts)
    for _ in range(random.choice([0, 0, 1, 2])):
        parts.insert(random.randrange(len(parts) + 1), random.choice(FILL))
    return typo(" ".join(p for p in parts if p)), y

data = [sample() for _ in range(60000)]
X = np.stack([features(t) for t, _ in data]); Y = np.array([y for _, y in data])
off = np.cumsum([0] + SLOTS)
params = [rng.normal(0, .2, (DIM, HID)).astype(np.float32), np.zeros(HID, np.float32),
          rng.normal(0, .1, (HID, off[-1])).astype(np.float32), np.zeros(off[-1], np.float32)]
m = [np.zeros_like(p) for p in params]; v = [np.zeros_like(p) for p in params]; t = 0
for epoch in range(14):
    order = rng.permutation(len(X))
    for s in range(0, len(X), 128):
        b = order[s:s+128]; W1, b1, W2, b2 = params
        h = np.maximum(X[b] @ W1 + b1, 0); z = h @ W2 + b2; dz = np.zeros_like(z)
        for i in range(5):
            part = z[:, off[i]:off[i+1]]; p = np.exp(part - part.max(1, keepdims=True)); p /= p.sum(1, keepdims=True)
            p[np.arange(len(b)), Y[b, i]] -= 1; dz[:, off[i]:off[i+1]] = p / len(b)
        dh = (dz @ W2.T) * (h > 0)
        grads = [X[b].T @ dh + 1e-5 * W1, dh.sum(0), h.T @ dz + 1e-5 * W2, dz.sum(0)]
        t += 1
        for i, g in enumerate(grads):
            m[i] = .9*m[i] + .1*g; v[i] = .999*v[i] + .001*g*g
            params[i] -= .006 * (m[i]/(1-.9**t)) / (np.sqrt(v[i]/(1-.999**t)) + 1e-8)

W1, b1, W2, b2 = params
out = ["// Tu dong sinh boi tools/train_brain.py. Khong sua tay.",
       f"constexpr int BRAIN_DIM = {DIM}, BRAIN_HID = {HID}, BRAIN_OUT = {off[-1]};"]
for name, a in [("W1", W1), ("B1", b1), ("W2", W2), ("B2", b2)]:
    scale = float(np.abs(a).max()) / 127
    q = np.round(a / scale).astype(np.int8)
    a[...] = q * np.float32(scale)   # danh gia dung ban da luong tu hoa
    out.append(f"constexpr float {name}_SCALE = {scale:.9f}f;")
    out.append(f"constexpr signed char {name}[{q.size}] = {{")
    flat = q.ravel()
    out += [",".join(map(str, flat[i:i+32])) + "," for i in range(0, flat.size, 32)]
    out.append("};")
pathlib.Path(__file__).parent.parent.joinpath("src/ai/Weights.inc").write_text("\n".join(out) + "\n")

# Cau tu viet, khong nam trong khuon sinh du lieu.
HELD = [("cho mình cảnh có san hô và cá", "ocean"), ("muốn nhìn như đang lặn dưới biển", "ocean"), ("hoa đào rơi lãng mạn", "sakura"),
 ("game xèng ngày xưa", "retro"), ("phố đêm đầy đèn neon", "cyberpunk"), ("nơi quỷ sinh sống", "hell"), ("bay giữa các vì sao", "space"),
 ("khu rừng rậm rạp", "nature"), ("xứ sở tuyết trắng", "ice"), ("càng đơn giản càng tốt", "minimalist"), ("ngôi đền bỏ hoang từ xa xưa", "ancient"),
 ("bên trong máy tính", "technology"), ("trên chín tầng mây cùng thiên thần", "heaven"), ("dung nham sôi sục", "volcano"),
 ("xưởng máy đầy bánh răng", "industrial"), ("dưới vực biển tối đen có sứa", "deep-ocean"), ("vương quốc phù thủy", "fantasy"),
 ("chỉ hai màu đen và trắng", "monochrome"), ("frozen mountain", "ice"), ("spaceship among planets", "space"), ("lost temple in egypt", "ancient"), ("magic forest of wizards", "fantasy")]
names = list(STYLES)
hit = 0
for text, want in HELD:
    z = np.maximum(features(text) @ W1 + b1, 0) @ W2 + b2
    got = (["-"] + names)[int(z[:21].argmax())]
    hit += got == want
    if got != want: print("sai:", text, "->", got, "(dung:", want + ")")
print(f"Cau tu viet: {hit}/{len(HELD)} dung phong cach")
