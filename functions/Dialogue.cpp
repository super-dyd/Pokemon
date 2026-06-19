#include "Dialogue.h"
#include "F_all.h"      // 引用 battle()
#include <iostream>
#include <cstdlib>

using namespace std;

// ===== 内部辅助函数 =====

// 根据敌方名称获取出场剧情文本（模棱两可，不让玩家轻易猜出元素）
static string getEncounterText(const string& name)
{
    if (name == "钢甲卫")
        return "一只身披厚重外壳的生物挡在前方，沉默寡言，纹丝不动。\n"
               "它的外壳在阳光下泛着暗淡的光泽，表面布满划痕——那是岁月的印记。\n"
               "身形笨重但给人一种坚不可摧的感觉，似乎任何冲击都无法撼动它。";
    else if (name == "翠叶灵")
        return "一只小巧玲珑的生物正趴在路边。\n"
               "它半眯着眼睛，一副慵懒满足的模样，周围的空气似乎格外清新。\n"
               "动作轻盈柔和，举手投足间透着一股从容不迫的气质。";
    else if (name == "涟漪贝")
        return "不远处有什么东西在反光——走近一看，是一只藏在硬壳里的小家伙。\n"
               "它正吐着泡泡自娱自乐，泡泡表面流转着奇异的色彩。\n"
               "外表看起来天真贪玩，但那壳的厚度让人不敢轻易小看。";
    else if (name == "炎蹄兽")
        return "一股热浪扑面而来，前方站着一只鬃毛张扬的小兽。\n"
               "它昂首挺胸，眼神凌厉，四肢不安分地刨着地面，仿佛随时要扑上来。\n"
               "浑身散发着好斗的气息，一看就是个不喜欢讲道理的主。";
    else if (name == "岩铠熊")
        return "你差点踩到一块圆滚滚的\"石头\"——直到它打了个哈欠。\n"
               "原来是一只缩成一团的小兽，背上覆盖着凹凸不平的硬质外壳。\n"
               "它小心翼翼地瞄了你一眼，似乎在犹豫要不要继续装死。";
    else if (name == "雷翼蝠")
        return "一阵尖锐的叫声划破空气——一只双翼微张的小兽倒挂在头顶。\n"
               "它的翼膜上有若隐若现的流光窜动，空气中传来细微的噼啪声。\n"
               "眼神警惕而躁动，仿佛下一秒就会暴起扑来。";
    else if (name == "暗影守卫")
        return "前方的空气突然变得凝重，一团浓雾从地面升起，遮蔽了视线。\n"
               "雾中亮起一对猩红的光点，死死锁定了你的位置。\n"
               "某种古老的存在拦住了去路——没有退路，只能迎战！";
    else if (name == "混沌龙")
        return "地面开始震颤，裂开的缝隙中喷涌出绚烂的光芒，五彩交织。\n"
               "一个庞然大物从深渊中缓缓升起，鳞片折射着令人目眩的华光。\n"
               "这是传说中沉睡在世界尽头的存在——冒险者的最终试炼！";
    else
        return "一个未知的宝可梦出现在你面前！";
}

// 根据敌方名称获取暗线线索文本（第一轮前展示）
static string getClueText(const string& name)
{
    if (name == "钢甲卫")
        return "线索1：它的铠甲在阳光下泛着冷冽的金属光泽，表面有细密的锻造纹路，仿佛每一道痕迹都是岁月的刻印。\n"
               "线索2：它每次轻微移动时都伴随着沉重的金属撞击声，地面随之微微震动——那是实打实的重量。\n"
               "线索3：它的眼神坚定而深沉，不屑于花哨的把戏，信奉力量才是唯一的真理。";
    else if (name == "翠叶灵")
        return "线索1：它头顶的嫩芽随风轻轻摇摆，散发着清新怡人的草木气息——那是雨后森林特有的味道。\n"
               "线索2：它所站之处的小草比周围的更加翠绿茂盛，仿佛它的存在本身就是生命力的源泉。\n"
               "线索3：它的眼神温柔如春日的微风，让人不由自主地放下戒备——它似乎从不主动伤害任何人。";
    else if (name == "涟漪贝")
        return "线索1：它身边的地面总是湿漉漉的，空气中弥漫着淡淡的咸湿水汽，偶尔飘来海浪般的清新气息。\n"
               "线索2：它喜欢吐出水泡，那些水泡在阳光下折射出绚丽的七彩光芒——像彩虹一样转瞬即逝。\n"
               "线索3：它行动时轻盈灵动，隐隐能听到细微的水流声，仿佛一条小溪在欢快地流淌。";
    else if (name == "炎蹄兽")
        return "线索1：它的鬃毛燃烧着永不熄灭的烈焰，周围的空气因为高温而扭曲变形——靠近它就像靠近一团篝火。\n"
               "线索2：地面被它的四蹄踏出焦黑的印记，干枯的树叶飘到它附近会瞬间卷曲燃烧。\n"
               "线索3：它的呼吸像鼓风箱一样炽热，带着灼热的气息从不掩饰自己的存在——它不屑于任何伪装。";
    else if (name == "岩铠熊")
        return "线索1：它蜷缩起来时，背上的岩石甲壳让它看起来就是一块毫不起眼的山石——伪装是天性。\n"
               "线索2：它的脚掌厚重有力，踩在地面上留下深深的印记，每一步都很扎实。\n"
               "线索3：它移动时会带起一阵泥土和碎石，空气中弥漫着雨后泥土的气息。";
    else if (name == "雷翼蝠")
        return "线索1：它展开双翼时，翼膜上隐约有蓝白色的电流若隐若现，空气中传来噼啪的细微声响。\n"
               "线索2：它飞过的地方，空气中残留着淡淡的臭氧味——那是雷电经过后的独特气息。\n"
               "线索3：它的眼睛在黑暗中闪烁着危险的紫色电光，身体周围偶尔窜出一丝不受控制的电弧。";
    else
        return "线索：这只宝可梦似乎有着独特的气息...";
}

// 根据敌方名称获取喜好提示文本
static string getLikeHint(const string& name)
{
    if (name == "钢甲卫")
        return "它似乎在打量着你的装备...对坚硬的矿物格外感兴趣。";
    else if (name == "翠叶灵")
        return "它轻轻嗅着空气，似乎对纯净的水源很敏感。";
    else if (name == "涟漪贝")
        return "它的目光在你身上游移，好像对闪亮的东西充满好奇。";
    else if (name == "炎蹄兽")
        return "它盯着你，仿佛在等待一个能证明实力的信物。";
    else if (name == "岩铠熊")
        return "它的鼻子抽动了几下...似乎闻到了什么甜丝丝的味道。";
    else if (name == "雷翼蝠")
        return "它的翼膜微微发光，似乎对能共鸣的矿石特别敏感。";
    else
        return "它似乎对某种东西很感兴趣...";
}

// 根据敌方名称获取追加线索文本（第一轮D选项）
static string getExtraClue(const string& name)
{
    if (name == "钢甲卫")
        return "钢甲卫的爪尖闪烁着冰冷的金属光泽，每次挥动时都会在空气中留下细小的金属粉末——这种硬度，绝非普通岩石能比。";
    else if (name == "翠叶灵")
        return "翠叶灵似乎对身边的植物特别亲近，它触碰过的枯枝会重新抽芽，路边的野花在它靠近时会开得更艳。";
    else if (name == "涟漪贝")
        return "观察涟漪贝的贝壳，发现上面附着细小的水珠，它似乎和水有着密切的联系。它经过的地方，泥土会变得湿润柔软。";
    else if (name == "炎蹄兽")
        return "炎蹄兽身边的温度明显高于其他地方，枯叶靠近它时会自然卷曲燃烧。它拥有火焰般炽热的能量。";
    else if (name == "岩铠熊")
        return "岩铠熊背上的岩石表面附着厚厚的尘土和苔藓，像是长期在泥土中打滚。它每次落脚都会带起一小片尘土飞扬。";
    else if (name == "雷翼蝠")
        return "雷翼蝠双翼扇动时带起的风中有细小的电火花在蹦跳，它的栖息地周围有明显烧焦的痕迹，空气中臭氧的气味久久不散。";
    else
        return "你仔细观察，但没能发现更多线索...";
}

// 根据敌方名称和轮次获取对话文本
static string getRoundText(const string& name, int round)
{
    if (name == "钢甲卫")
    {
        if (round == 1)
            return "钢甲卫默默注视着你，等待你先开口...";
        else if (round == 2)
            return "钢甲卫微微点头，似乎愿意继续交谈...";
        else if (round == 3)
            return "钢甲卫的眼中闪过一丝兴趣，你感觉它开始认真听你说话...";
        else // round == 4
            return "钢甲卫似乎在思考你们之间的对话，它的态度明显缓和了不少...";
    }
    else if (name == "翠叶灵")
    {
        if (round == 1)
            return "翠叶灵歪着头看你，头顶的嫩芽轻轻摇摆...";
        else if (round == 2)
            return "翠叶灵似乎对你放下了戒心，靠得更近了一些...";
        else if (round == 3)
            return "翠叶灵轻声哼鸣，它的心情似乎越来越好了...";
        else
            return "翠叶灵温柔地注视着你，似乎在等你说出心里话...";
    }
    else if (name == "涟漪贝")
    {
        if (round == 1)
            return "涟漪贝吐出一个泡泡，好奇地打量着你...";
        else if (round == 2)
            return "涟漪贝欢快地吐出一串七彩泡泡，似乎在邀请你一起玩...";
        else if (round == 3)
            return "涟漪贝的泡泡越来越多，它看起来玩得正开心...";
        else
            return "涟漪贝停下了吐泡泡，认真地看着你，似乎在期待什么...";
    }
    else if (name == "炎蹄兽")
    {
        if (round == 1)
            return "炎蹄兽打了个响鼻，不屑地瞥了你一眼...";
        else if (round == 2)
            return "炎蹄兽的前蹄刨了刨地面，似乎对你有了点兴趣...";
        else if (round == 3)
            return "炎蹄兽的鬃毛火焰微微收敛，它开始认真听你说话...";
        else
            return "炎蹄兽低吼一声，但这次听起来不再那么咄咄逼人...";
    }
    else if (name == "岩铠熊")
    {
        if (round == 1)
            return "岩铠熊依然蜷缩着，只露出一只眼睛偷偷看你...";
        else if (round == 2)
            return "岩铠熊稍微舒展了一点，但还是保持防御姿态...";
        else if (round == 3)
            return "岩铠熊缓缓抬起头，似乎开始信任你了...";
        else
            return "岩铠熊不再躲藏，正面看着你，眼神里多了一丝温和...";
    }
    else if (name == "雷翼蝠")
    {
        if (round == 1)
            return "雷翼蝠倒挂着，不耐烦地扇动翅膀，发出噼啪的电火花...";
        else if (round == 2)
            return "雷翼蝠停止了躁动，用那双发光的眼睛盯着你...";
        else if (round == 3)
            return "雷翼蝠双翼上的电流稍微减弱了一些，它似乎在克制自己的脾气...";
        else
            return "雷翼蝠安静了下来，虽然眼神依旧锐利，但不再那么敌对了...";
    }
    return "";
}

// 获取第N轮的选项文本（返回 A/B/C 三个选项 + 第一轮额外 D 选项）
// 正确选项 = 好感+2, 错误选项 = 好感-1, 中性选项 = ±0
// 返回：选项文本和正误标记
struct RoundOptions {
    string optionA, optionB, optionC;
    string optionD;          // 仅第一轮有效（追加线索）
    string correctChoices;   // 正确选项字符集，如 "AB" 表示A和B都对
    string neutralChoices;   // 中性选项字符集，如 "B"
    string wrongChoices;     // 错误选项字符集，如 "C"
    bool hasExtraClue;       // 第一轮为true
};

static RoundOptions getRoundOptions(const string& name, int round)
{
    RoundOptions opt;
    opt.hasExtraClue = (round == 1);

    // 所有宝可梦的第一轮有 D（追加线索）选项
    if (round == 1)
        opt.optionD = "D. 【追加线索】放弃本轮，获取额外线索";

    if (name == "钢甲卫")
    {
        if (round == 1)
        {
            opt.optionA = "A. \"你真的在这里修炼了百年吗？我想听你的故事。\"";
            opt.optionB = "B. \"你这身铠甲太酷了，怎么打造的？\"";
            opt.optionC = "C. \"别挡路，我对石头没兴趣。\"";
            opt.correctChoices = "AB";
            opt.neutralChoices = "";
            opt.wrongChoices = "C";
        }
        else if (round == 2)
        {
            opt.optionA = "A. \"修炼百年一定很孤独吧？你不想有个伙伴吗？\"";
            opt.optionB = "B. \"你见过的最强对手是谁？\"";
            opt.optionC = "C. \"你除了硬，还有什么本事？\"";
            opt.correctChoices = "A";
            opt.neutralChoices = "B";
            opt.wrongChoices = "C";
        }
        else if (round == 3)
        {
            opt.optionA = "A. \"你的防御力这么强，有什么秘诀教教我？\"";
            opt.optionB = "B. \"如果有一天你卸下铠甲，会是什么样子？\"";
            opt.optionC = "C. \"听说火焰能熔化一切金属...\"";
            opt.correctChoices = "A";
            opt.neutralChoices = "B";
            opt.wrongChoices = "C";
        }
        else // round == 4 — 不含送礼，送礼独立进行
        {
            opt.optionA = "A. \"你的力量很强大，我认可你。\"";
            opt.optionB = "B. \"如果有一天你卸下铠甲，会是什么样子？\"";
            opt.optionC = "C. \"听说火焰能熔化一切金属...\"";
            opt.correctChoices = "A";
            opt.neutralChoices = "B";
            opt.wrongChoices = "C";
        }
    }
    else if (name == "翠叶灵")
    {
        if (round == 1)
        {
            opt.optionA = "A. \"好可爱的小家伙，我能摸摸你的头吗？\"";
            opt.optionB = "B. \"你头顶的叶子真好看！怎么养的？\"";
            opt.optionC = "C. \"弱不禁风的样子，走开。\"";
            opt.correctChoices = "AB";
            opt.neutralChoices = "";
            opt.wrongChoices = "C";
        }
        else if (round == 2)
        {
            opt.optionA = "A. \"你一定很喜欢大自然吧？我也是。\"";
            opt.optionB = "B. \"你看起来好温柔，你应该不喜欢战斗吧？\"";
            opt.optionC = "C. \"软绵绵的还能叫宝可梦？\"";
            opt.correctChoices = "A";
            opt.neutralChoices = "B";
            opt.wrongChoices = "C";
        }
        else if (round == 3)
        {
            opt.optionA = "A. \"你头顶的叶子能结果实吗？好神奇！\"";
            opt.optionB = "B. \"你有没有什么梦想？\"";
            opt.optionC = "C. \"听说木最怕砍伐和火焰...\"";
            opt.correctChoices = "A";
            opt.neutralChoices = "B";
            opt.wrongChoices = "C";
        }
        else // round == 4
        {
            opt.optionA = "A. \"和我一起走吧，我想保护你。\"";
            opt.optionB = "B. \"你有没有什么梦想？\"";
            opt.optionC = "C. \"听说木最怕砍伐和火焰...\"";
            opt.correctChoices = "A";
            opt.neutralChoices = "B";
            opt.wrongChoices = "C";
        }
    }
    else if (name == "涟漪贝")
    {
        if (round == 1)
        {
            opt.optionA = "A. \"你吐的泡泡好漂亮！能教我怎么吹吗？\"";
            opt.optionB = "B. \"你的贝壳真好看，平时住在哪里呀？\"";
            opt.optionC = "C. \"别在这儿玩水了，弄我一身！\"";
            opt.correctChoices = "AB";
            opt.neutralChoices = "";
            opt.wrongChoices = "C";
        }
        else if (round == 2)
        {
            opt.optionA = "A. \"你平时喜欢玩什么游戏呀？我想跟你玩！\"";
            opt.optionB = "B. \"你的贝壳里面藏着什么秘密呀？\"";
            opt.optionC = "C. \"整天就知道玩，幼稚。\"";
            opt.correctChoices = "A";
            opt.neutralChoices = "B";
            opt.wrongChoices = "C";
        }
        else if (round == 3)
        {
            opt.optionA = "A. \"听说你认真起来贝壳会变得很硬，是真的吗？\"";
            opt.optionB = "B. \"你见过大海吗？我猜你一定很向往。\"";
            opt.optionC = "C. \"贝壳再硬也挡不住滚烫的岩浆吧？\"";
            opt.correctChoices = "A";
            opt.neutralChoices = "B";
            opt.wrongChoices = "C";
        }
        else // round == 4
        {
            opt.optionA = "A. \"你是我见过最有趣的宝可梦，做朋友吧！\"";
            opt.optionB = "B. \"你见过大海吗？我猜你一定很向往。\"";
            opt.optionC = "C. \"贝壳再硬也挡不住滚烫的岩浆吧？\"";
            opt.correctChoices = "A";
            opt.neutralChoices = "B";
            opt.wrongChoices = "C";
        }
    }
    else if (name == "炎蹄兽")
    {
        if (round == 1)
        {
            opt.optionA = "A. \"你的火焰好厉害！是与生俱来的吗？\"";
            opt.optionB = "B. \"听说你从没输过？我们来比一比！\"";
            opt.optionC = "C. \"小心别把自己烧着了，嘚瑟什么。\"";
            opt.correctChoices = "AB";
            opt.neutralChoices = "";
            opt.wrongChoices = "C";
        }
        else if (round == 2)
        {
            opt.optionA = "A. \"我想变得像你一样强！你愿意教我吗？\"";
            opt.optionB = "B. \"你最强的战斗是哪一场？快讲讲！\"";
            opt.optionC = "C. \"火焰再旺，终有熄灭的一天。\"";
            opt.correctChoices = "A";
            opt.neutralChoices = "B";
            opt.wrongChoices = "C";
        }
        else if (round == 3)
        {
            opt.optionA = "A. \"你的速度真快！怎么练出来的？\"";
            opt.optionB = "B. \"你有害怕的东西吗？不会吧不会吧？\"";
            opt.optionC = "C. \"听说有一种力量能让火焰熄灭...\"";
            opt.correctChoices = "A";
            opt.neutralChoices = "B";
            opt.wrongChoices = "C";
        }
        else // round == 4
        {
            opt.optionA = "A. \"总有一天，我会和你并肩作战。\"";
            opt.optionB = "B. \"你有害怕的东西吗？不会吧不会吧？\"";
            opt.optionC = "C. \"听说有一种力量能让火焰熄灭...\"";
            opt.correctChoices = "A";
            opt.neutralChoices = "B";
            opt.wrongChoices = "C";
        }
    }
    else if (name == "岩铠熊")
    {
        if (round == 1)
        {
            opt.optionA = "A. \"别怕，我不会伤害你的，放松一点。\"";
            opt.optionB = "B. \"你的伪装好厉害！我完全没看出来。\"";
            opt.optionC = "C. \"一块石头有什么好看的。\"";
            opt.correctChoices = "AB";
            opt.neutralChoices = "";
            opt.wrongChoices = "C";
        }
        else if (round == 2)
        {
            opt.optionA = "A. \"你一定很擅长防守和保护自己吧？\"";
            opt.optionB = "B. \"你平时都躲在哪些地方呀？\"";
            opt.optionC = "C. \"缩头乌龟，出来堂堂正正打一架！\"";
            opt.correctChoices = "A";
            opt.neutralChoices = "B";
            opt.wrongChoices = "C";
        }
        else if (round == 3)
        {
            opt.optionA = "A. \"我相信你不是胆小，只是谨慎罢了。这是智慧。\"";
            opt.optionB = "B. \"你背上的石头重不重？我帮你背一块？\"";
            opt.optionC = "C. \"慢吞吞的，能追上谁啊？\"";
            opt.correctChoices = "A";
            opt.neutralChoices = "B";
            opt.wrongChoices = "C";
        }
        else // round == 4
        {
            opt.optionA = "A. \"无论你信不信任我，我都会站在你这边。\"";
            opt.optionB = "B. \"你背上的石头重不重？我帮你背一块？\"";
            opt.optionC = "C. \"慢吞吞的，能追上谁啊？\"";
            opt.correctChoices = "A";
            opt.neutralChoices = "B";
            opt.wrongChoices = "C";
        }
    }
    else if (name == "雷翼蝠")
    {
        if (round == 1)
        {
            opt.optionA = "A. \"你的翅膀好酷！速度一定很快吧？\"";
            opt.optionB = "B. \"看得出来你很强，我不想跟你作对。\"";
            opt.optionC = "C. \"吱吱喳喳的吵死了！能安静点吗？\"";
            opt.correctChoices = "AB";
            opt.neutralChoices = "";
            opt.wrongChoices = "C";
        }
        else if (round == 2)
        {
            opt.optionA = "A. \"你的速度我根本看不清！怎么练到这么快？\"";
            opt.optionB = "B. \"你是不是特别讨厌那种又笨又重的东西？\"";
            opt.optionC = "C. \"飞得快有什么用？还不是到处躲雨。\"";
            opt.correctChoices = "A";
            opt.neutralChoices = "B";
            opt.wrongChoices = "C";
        }
        else if (round == 3)
        {
            opt.optionA = "A. \"你是不是并没有看起来那么暴躁？\"";
            opt.optionB = "B. \"你也想有一个可以信赖的伙伴吗？\"";
            opt.optionC = "C. \"你也就嗓门大了点。\"";
            opt.correctChoices = "A";
            opt.neutralChoices = "B";
            opt.wrongChoices = "C";
        }
        else // round == 4
        {
            opt.optionA = "A. \"你的力量很独特，我很欣赏你。\"";
            opt.optionB = "B. \"你也想有一个可以信赖的伙伴吗？\"";
            opt.optionC = "C. \"你也就嗓门大了点。\"";
            opt.correctChoices = "A";
            opt.neutralChoices = "B";
            opt.wrongChoices = "C";
        }
    }
    else
    {
        // 默认占位
        opt.optionA = "A. \"你好，很高兴认识你！\"";
        opt.optionB = "B. \"今天天气不错...\"";
        opt.optionC = "C. \"走开，我不想和你说话。\"";
        opt.correctChoices = "A";
        opt.neutralChoices = "B";
        opt.wrongChoices = "C";
    }

    return opt;
}

// 根据敌方名称获取送礼正确对话
static string getGiftCorrectText(const string& name)
{
    if (name == "钢甲卫")
        return "\"" + name + "\"：这块磨刀石...纹路细腻，质地坚硬。你懂我需要什么。";
    else if (name == "翠叶灵")
        return "\"" + name + "\"：这是...清晨第一缕阳光下的露水？好纯净的味道，谢谢你！";
    else if (name == "涟漪贝")
        return "\"" + name + "\"：哇！这个贝壳在阳光下会变出七种颜色！你怎么知道我最喜欢这个！";
    else if (name == "炎蹄兽")
        return "\"" + name + "\"：哼...这枚勋章，是你认可我实力的意思吗？...好吧，我承认你眼光不错。";
    else if (name == "岩铠熊")
        return "\"" + name + "\"：......（嗅了嗅）甜的？石头怎么会是甜的...但是好香。我...我收下了。";
    else if (name == "雷翼蝠")
        return "\"" + name + "\"：雷鸣石！里面的电流还在跳动...你竟然能找到这种好东西。不错。";
    else
        return "\"" + name + "\"：谢谢你！这份礼物我很喜欢！";
}

// 根据敌方名称获取送礼错误文本
static string getGiftWrongText(const string& name)
{
    if (name == "钢甲卫")
        return "\"" + name + "\"：...这不是我需要的。";
    else if (name == "翠叶灵")
        return "\"" + name + "\"：嗯...谢谢你，但这不是我喜欢的东西。";
    else if (name == "涟漪贝")
        return "\"" + name + "\"：唔...这个不够闪亮呢。";
    else if (name == "炎蹄兽")
        return "\"" + name + "\"：这是什么？我可不需要这种东西！";
    else if (name == "岩铠熊")
        return "\"" + name + "\"：......（摇了摇头，似乎不太感兴趣）";
    else if (name == "雷翼蝠")
        return "\"" + name + "\"：啧...我要这个干什么？拿回去吧。";
    else
        return "\"" + name + "\"：这个...好像不太对。";
}

// 根据敌方名称获取满好感回礼文本
static string getGiftReplyText(const string& name)
{
    if (name == "钢甲卫")
        return "\"" + name + "\"：千锤百炼，方得此物。收下吧，它曾守护我百年。";
    else if (name == "翠叶灵")
        return "\"" + name + "\"：这是我用一整年孕育的种子，种下它，生命就会延续。";
    else if (name == "涟漪贝")
        return "\"" + name + "\"：这颗珠子是我在海底最深处的秘密，现在分享给你啦~";
    else if (name == "炎蹄兽")
        return "\"" + name + "\"：我的火焰分你一缕！带着它去战斗，别给我丢脸！";
    else if (name == "岩铠熊")
        return "\"" + name + "\"：这块石头跟了我很久...它能感知危险。你拿着，比在我这儿有用。";
    else if (name == "雷翼蝠")
        return "\"" + name + "\"：这缕闪电我养了很久，给你。别用它欺负弱者，不然我饶不了你。";
    else
        return "\"" + name + "\"：这是我的礼物，收下吧！";
}


// ===== 公开函数实现 =====

void encounterIntro(const Pokemon& enemy)
{
    string name = enemy.getName();

    cout << "\n========================================" << endl;
    cout << "  【遭遇】 " << name << endl;
    cout << "========================================" << endl;
    cout << getEncounterText(name) << endl;
    cout << "----------------------------------------" << endl;
    cout << "[提示] 请根据以上描述，猜测对方的元素属性，" << endl;
    cout << "       调整你的技能栏，准备应对可能的战斗。" << endl;
    cout << "========================================\n" << endl;

    // 暂停，让玩家有时间调整
    cout << "按回车键继续...";
    cin.get();
}

void bossIntro(const Pokemon& boss)
{
    string name = boss.getName();

    cout << "\n========================================" << endl;
    cout << "  【BOSS战】 " << name << endl;
    cout << "========================================" << endl;
    cout << getEncounterText(name) << endl;
    cout << "----------------------------------------" << endl;
    cout << "没有退路——准备战斗！" << endl;
    cout << "========================================\n" << endl;

    cout << "按回车键继续...";
    cin.get();
}

bool dialogue(Pokemon& player, Pokemon& enemy)
{
    string enemyName = enemy.getName();
    string enemyElement = enemy.getElement();

    // ===== 1. 出场剧情（让玩家观察猜测元素）=====
    encounterIntro(enemy);

    // ===== 2. 展示暗线线索 =====
    cout << "\n========================================" << endl;
    cout << "  【暗线线索】" << endl;
    cout << "========================================" << endl;
    cout << getClueText(enemyName) << endl;
    cout << "========================================\n" << endl;

    // ===== 3. 初始化好感度 =====
    int favor = 3;  // 起始好感度3点
    enemy.setFavorability(favor);

    cout << "\n你决定与 " << enemyName << " 交流..." << endl;
    cout << "起始好感度: " << favor << "/10\n" << endl;

    // ===== 4. 四轮对话循环 =====
    bool hintShown = false;  // 好感≥5提示是否已显示过
    for (int round = 1; round <= 4; round++)
    {
        cout << "========================================" << endl;
        cout << "  【第 " << round << " 轮对话】 好感度: " << favor << "/10" << endl;
        cout << "========================================" << endl;

        // 打印本轮对话文本
        cout << "\n" << getRoundText(enemyName, round) << endl;
        cout << endl;

        // 获取本轮选项
        RoundOptions opt = getRoundOptions(enemyName, round);

        // 打印选项
        cout << opt.optionA << endl;
        cout << opt.optionB << endl;
        cout << opt.optionC << endl;
        if (opt.hasExtraClue)
            cout << opt.optionD << endl;
        cout << "----------------------------------------" << endl;

        // 输入选项
        char choice;
        while (true)
        {
            if (opt.hasExtraClue)
                cout << "请选择(A/B/C/D): ";
            else
                cout << "请选择(A/B/C): ";
            cin >> choice;
            cin.ignore(1000, '\n');

            if (choice == 'A' || choice == 'a' || choice == 'B' || choice == 'b'
                || choice == 'C' || choice == 'c')
                break;
            if (opt.hasExtraClue && (choice == 'D' || choice == 'd'))
                break;
            if (opt.hasExtraClue)
                cout << "输入无效，请输入A、B、C或D！" << endl;
            else
                cout << "输入无效，请输入A、B或C！" << endl;
        }

        choice = (choice >= 'a' && choice <= 'd') ? (choice - 'a' + 'A') : choice;

        if (opt.hasExtraClue && choice == 'D')
        {
            // 追加线索：放弃本轮，获取额外线索
            cout << "\n（你决定放弃本轮对话，仔细观察对方...）" << endl;
            cout << "----------------------------------------" << endl;
            cout << getExtraClue(enemyName) << endl;
            cout << "----------------------------------------" << endl;
            cout << "[好感度不变]" << endl;
        }
        else
        {
            // 判断正误：用 find 检查选项字符是否在对应集合中
            if (opt.correctChoices.find(choice) != string::npos)
            {
                favor += 2;
                if (favor > 10) favor = 10;
                cout << "\n" << enemyName << " 对你的回答很满意！好感度 +2" << endl;
            }
            else if (opt.neutralChoices.find(choice) != string::npos)
            {
                cout << "\n" << enemyName << " 似乎没什么特别的反应...好感度不变" << endl;
            }
            else // wrongChoice
            {
                favor -= 1;
                cout << "\n" << enemyName << " 似乎不太认同你的说法...好感度 -1" << endl;
            }
        }

        // ===== 实时检测好感度 =====
        if (favor <= 0)
        {
            cout << "\n----------------------------------------" << endl;
            cout << enemyName << "：我不想再和你聊了！" << endl;
            cout << "好感度归零，进入战斗！" << endl;
            cout << "----------------------------------------\n" << endl;
            enemy.setFavorability(0);
            return false;
        }

        // 好感度 >= 5：解锁喜好提示（仅首次）
        if (favor >= 5 && !hintShown)
        {
            cout << "\n[提示] 好感度达到5点，你注意到了一些细节..." << endl;
            cout << getLikeHint(enemyName) << endl;
            hintShown = true;
        }

        // 好感度 >= 10：提前结束对话
        if (favor >= 10)
        {
            cout << "\n" << enemyName << " 已经完全信任你了！" << endl;
            break;
        }

        cout << endl;
    }

    // ===== 5. 送礼阶段 =====
    cout << "\n========================================" << endl;
    cout << "  对话结束，你可以选择送一份礼物" << endl;
    cout << "========================================" << endl;
    cout << "1. 送礼  2. 跳过" << endl;
    cout << "----------------------------------------" << endl;

    char giftChoice;
    while (true)
    {
        cout << "请选择(1/2): ";
        cin >> giftChoice;
        cin.ignore(1000, '\n');
        if (giftChoice == '1' || giftChoice == '2') break;
        cout << "输入无效，请输入1或2！" << endl;
    }

    if (giftChoice == '1')
    {
        cout << "\n你拿出了精心准备的礼物..." << endl;

        // 列出可用道具
        cout << "你拥有的好感度道具: 磨刀石 / 晨露瓶 / 彩虹贝 / 烈焰勋章 / 蜜糖石 / 雷鸣石" << endl;
        cout << "请输入礼物名称: ";
        string giftName;
        getline(cin, giftName);

        string likedGift = enemy.getLikedGift();

        if (giftName == likedGift)
        {
            // 送对了
            favor += 3;
            if (favor > 10) favor = 10;
            cout << "\n" << getGiftCorrectText(enemyName) << endl;
            cout << "好感度 +3！当前好感度: " << favor << "/10" << endl;
        }
        else
        {
            // 送错了
            favor -= 1;
            cout << "\n" << getGiftWrongText(enemyName) << endl;
            cout << "好感度 -1...当前好感度: " << favor << "/10" << endl;
        }

        // 送完礼再次检测好感度
        if (favor <= 0)
        {
            cout << "\n" << enemyName << " 对你的礼物很不满意，好感度归零！" << endl;
            enemy.setFavorability(0);
            return false;
        }
    }
    else
    {
        cout << "\n你决定不送礼。" << endl;
    }

    // ===== 6. 最终判定 =====
    enemy.setFavorability(favor);

    cout << "\n========================================" << endl;
    cout << "  最终好感度: " << favor << "/10" << endl;
    cout << "========================================" << endl;

    if (favor >= 8)
    {
        // 攻略成功 — 习得敌方元素技能
        cout << "\n" << enemyName << " 愿意教你它的元素技能！" << endl;

        // TODO: learnSkill(player, enemyElement);
        cout << "[系统] 你习得了 " << enemyElement << " 属性的技能！" << endl;

        if (favor >= 10)
        {
            // 满好感 — 额外获得回礼
            cout << "\n" << getGiftReplyText(enemyName) << endl;

            string giftReply = enemy.getGiftReply();
            string giftReplyDesc = enemy.getGiftReplyDesc();
            cout << "[系统] 获得了 " << giftReply << "！" << endl;
            cout << "[效果] " << giftReplyDesc << endl;

            // 解析并应用回礼效果（永久加成到base属性）
            if (giftReplyDesc.find("防御+") != string::npos)
            {
                int val = stoi(giftReplyDesc.substr(giftReplyDesc.find("防御+") + 3));
                player.setBaseDef(player.getBaseDef() + val);
                cout << "  " << player.getName() << " 的基础防御永久+" << val << "！" << endl;
            }
            if (giftReplyDesc.find("攻击力+") != string::npos)
            {
                int val = stoi(giftReplyDesc.substr(giftReplyDesc.find("攻击力+") + 4));
                player.setBaseAtk(player.getBaseAtk() + val);
                cout << "  " << player.getName() << " 的基础攻击力永久+" << val << "！" << endl;
            }
            if (giftReplyDesc.find("速度+") != string::npos)
            {
                int val = stoi(giftReplyDesc.substr(giftReplyDesc.find("速度+") + 3));
                player.setBaseSpeed(player.getBaseSpeed() + val);
                cout << "  " << player.getName() << " 的基础速度永久+" << val << "！" << endl;
            }
            if (giftReplyDesc.find("HP+") != string::npos)
            {
                int val = stoi(giftReplyDesc.substr(giftReplyDesc.find("HP+") + 3));
                player.setBaseHp(player.getBaseHp() + val);
                cout << "  " << player.getName() << " 的基础HP永久+" << val << "！" << endl;
            }
            player.refreshAllAttributes();
        }

        return true;  // 攻略成功
    }
    else
    {
        // 攻略失败 — 进入战斗
        cout << "\n" << enemyName << " 觉得你还不够了解它..." << endl;
        cout << "好感度不足，进入战斗！\n" << endl;
        return false;
    }
}

int giftPhase(Pokemon& player, Pokemon& enemy, int favor)
{
    // 预留接口：独立的送礼阶段
    return favor;
}
