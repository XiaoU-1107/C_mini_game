#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <time.h>


/* 大致规则 */

//一局三次游戏，胜利一局就能拿奖金
//每一局的首次游戏会继承上一局最后一次游戏剩下的道具
//注意！你一次，都不能死！


/* 道具大全 */

//1.肾上腺素   - 偷取对方一件道具（不能偷肾上腺素）
//2.放大镜     - 查看当前子弹情况
//3.啤酒       - 退出当前子弹
//4.手锯       - 使枪能造成两点伤害（仅一次）
//5.逆转器     - 翻转当前子弹类型
//6.一次性手机 - 查看枪内随机一颗子弹的情况（无法预测当前子弹类型）
//7.香烟       - 恢复 1 点生命值
//8.过期药品   - 40%概率恢复 2 点生命值，60%概率扣除 1 点生命值
//9.手铐       - 跳过对方的一个回合


/* 初始化变量 */

char name[20];                // 玩家昵称
int PlayerItems[9] = { 0 };   // 玩家物品 0.针 1.镜 2.酒 3.锯 4.逆转 5.手机 6.烟 7.药 8.铐
int MachineItems[9] = { 0 };  // 电脑物品 0.针 1.镜 2.酒 3.锯 4.逆转 5.手机 6.烟 7.药 8.铐
int UpperLimitHP = 4;         // 生命上限
int PlayerHP = 4;             // 玩家生命值
int MachineHP = 4;            // 电脑生命值
int score = 0;                // 得分
int RealBullet = 3;           // 初始实弹
int VirtualBullet = 3;        // 初始虚弹
int cassette[6] = { 0 };      // 弹匣 1为实弹 2为虚弹
int TurnCounterA = 1;         // 大回合计数
int TurnCounterB = 1;         // 小回合计数
int WhoseTurn = 1;            // 轮到谁了 1为玩家 2为电脑
int input = 0;                // 输入缓存
int WitchBullet = 0;          // 第几发子弹
int DamageValue = 1;          // 伤害值
int MachineMemory[6] = { 0 }; // 电脑记忆 1为实弹 2为虚弹
int HandcuffsInfor = 0;       // 谁带着手铐 1为玩家 2为电脑
int WinHP = 0;                // HP余量总计
int RealBulletMem = 3;        // 剩余实弹记忆
int VirBulletMem = 3;         // 剩余虚弹记忆


/* 函数声明 */

void RefreshStatus(void);                // 刷新状态
void LineBreak(int x);                   // 制表换行
void FillBullet(void);                   // 填充弹匣
void shuffle(void);                      // 打乱弹匣
void UseItems(int items, int parameter); // 使用物品
void UseGun(int who);                    // 开枪
void epinephrine(int items);             // 肾上腺素
void MagnifyingGlass(void);               // 放大镜
void beer(void);                          // 啤酒
void saw(void);                          // 手锯
void inverter(void);                     // 逆转器
void MobilePhone(void);                  // 一次性手机
void cigarette(void);                    // 香烟
void ExpiredMedicine(void);              // 过期药品
void handcuffs(void);                    // 手铐
void RefreshHP(void);                    // 刷新生命
void RefreshItems(void);                 // 刷新物品
void RefreshTurn(void);                  // 刷新回合
void ScoreCalcu(void);                   // 加分计算
void MachineDeci(void);                  // 电脑决策
void BulletMemory(void);                 // 剩余实弹记忆
void PrintfCassError(void);              // 打印弹匣错误信息
void ItemsGuide(void);                   // 打印道具介绍
void PrintfMachine(void);                // 打印电脑记忆


/* 主函数 */

int main(void)
{
	printf("************\n");
	printf("** 恶  魔 **\n");
	printf("** 轮  盘 **\n");
	printf("************\n");
	// 获取玩家昵称
	printf("你的名字是：");
	scanf("%s", &name);
	printf("你好，%s", name);

	// 初始化随机种子
	srand(time(0));

	// 大回合循环
	while (1)
	{
		FillBullet();
		RefreshHP();
		RefreshItems();

		// 小回合循环
		while (WitchBullet < RealBullet + VirtualBullet && PlayerHP > 0 && MachineHP > 0)
		{
			RefreshStatus();

			// 玩家回合
			if (WhoseTurn == 1)
			{
				printf("\n------------\n输入0开枪\n输入99查看道具介绍\n");
				// 获得输入
				printf("\n\n请输入操作编号：");
				scanf("%d", &input);

				UseItems(input, 0);
			}
			// 电脑回合
			else
			{
				MachineDeci();
			}
			// 等待回车
			getchar();
			if (WhoseTurn == 1)
			{
				getchar();
			}
		}
		// 小回合结束，判断游戏进程
		// 如果玩家死了
		if (PlayerHP <= 0)
		{
			printf("\n\n\n你死了");
			return 0;
		}
		else
		{
			WinHP += PlayerHP;
			// 得分计算
			//ScoreCalcu();
			// 刷新回合（若一局结束则显示得分）
			RefreshTurn();
		}
		// 等待回车
		getchar();
	}

	return 0;
}

// 刷新状态函数
void RefreshStatus(void)
{
	// 打印回合数
	printf("\n------------\n");
	printf("回合 %d-%d", TurnCounterA, TurnCounterB);

	// 打印名字
	printf("\n------------\n");
	printf("%s\n", name);

	// 打印血条
	printf("HP: ");
	for (int i = 0; i < PlayerHP; i++)
	{
		printf("@");
	}

	// 打印物品列表
	printf("\n您的物品：	");
	int odevity = 1; // 判断奇偶行
	for (int i = 0; i < 9; i++)
	{
		if (0 != PlayerItems[i])
		{
			switch (i)
			{
			case 0: {
				printf("[1]肾上腺素 - %d", PlayerItems[0]);
				odevity++;
				LineBreak(odevity);
				break;
			}
			case 1: {
				printf("[2]放大镜   - %d", PlayerItems[1]);
				odevity++;
				LineBreak(odevity);
				break;
			}
			case 2: {
				printf("[3]啤酒     - %d", PlayerItems[2]);
				odevity++;
				LineBreak(odevity);
				break;
			}
			case 3: {
				printf("[4]手锯     - %d", PlayerItems[3]);
				odevity++;
				LineBreak(odevity);
				break;
			}
			case 4: {
				printf("[5]逆转器   - %d", PlayerItems[4]);
				odevity++;
				LineBreak(odevity);
				break;
			}
			case 5: {
				printf("[6]手机     - %d", PlayerItems[5]);
				odevity++;
				LineBreak(odevity);
				break;
			}
			case 6: {
				printf("[7]香烟     - %d", PlayerItems[6]);
				odevity++;
				LineBreak(odevity);
				break;
			}
			case 7: {
				printf("[8]过期药品 - %d", PlayerItems[7]);
				odevity++;
				LineBreak(odevity);
				break;
			}
			case 8: {
				printf("[9]手铐     - %d", PlayerItems[8]);
				odevity++;
				LineBreak(odevity);
				break;
			}
			default:
				break;

			}
		}

	}

	// 打印电脑信息
	printf("\n------------\n");
	printf("恶魔\n");

	// 打印血条
	printf("HP: ");
	for (int i = 0; i < MachineHP; i++)
	{
		printf("@");
	}

	// 打印物品列表
	printf("\nTA的物品：	");
	odevity = 1; // 判断奇偶行
	for (int i = 0; i < 9; i++)
	{
		if (0 != MachineItems[i])
		{
			switch (i)
			{
			case 0: {
				printf("[1]肾上腺素 - %d", MachineItems[0]);
				odevity++;
				LineBreak(odevity);
				break;
			}
			case 1: {
				printf("[2]放大镜   - %d", MachineItems[1]);
				odevity++;
				LineBreak(odevity);
				break;
			}
			case 2: {
				printf("[3]啤酒     - %d", MachineItems[2]);
				odevity++;
				LineBreak(odevity);
				break;
			}
			case 3: {
				printf("[4]手锯     - %d", MachineItems[3]);
				odevity++;
				LineBreak(odevity);
				break;
			}
			case 4: {
				printf("[5]逆转器   - %d", MachineItems[4]);
				odevity++;
				LineBreak(odevity);
				break;
			}
			case 5: {
				printf("[6]手机     - %d", MachineItems[5]);
				odevity++;
				LineBreak(odevity);
				break;
			}
			case 6: {
				printf("[7]香烟     - %d", MachineItems[6]);
				odevity++;
				LineBreak(odevity);
				break;
			}
			case 7: {
				printf("[8]过期药品 - %d", MachineItems[7]);
				odevity++;
				LineBreak(odevity);
				break;
			}
			case 8: {
				printf("[9]手铐     - %d", MachineItems[8]);
				odevity++;
				LineBreak(odevity);
				break;
			}
			default:
				break;

			}
		}

	}
}

// 制表换行函数
void LineBreak(int x)
{
	if (x % 2 == 0) {
		printf("\n");
	}
	else {
		printf("\t");
	}
}

// 填充弹匣
void FillBullet(void)
{
	// 确定子弹数量（随机）
	RealBullet = rand() % 3 + 1;
	VirtualBullet = rand() % 3 + 1;

	// 更改记忆
	RealBulletMem = RealBullet;
	VirBulletMem = VirtualBullet;

	// 预填充（按顺序）
	for (int i = 0; i < RealBullet; i++)
	{
		cassette[i] = 1;
	}
	for (int i = RealBullet; i < RealBullet + VirtualBullet; i++)
	{
		cassette[i] = 2;
	}

	// 打乱弹匣
	shuffle();

	// 清空读弹值
	WitchBullet = 0;
}

// 打乱弹匣
void shuffle(void)
{
	// 子弹数量
	int Bullet = RealBullet + VirtualBullet;

	// 元素交换缓存
	int SwapTemp = 0;

	// 随机数缓存
	int RandNum = 0;

	// 逐个交换元素
	for (int i = 0; i < Bullet; i++)
	{
		RandNum = rand() % Bullet;
		// 交换
		SwapTemp = cassette[i];
		cassette[i] = cassette[RandNum];
		cassette[RandNum] = SwapTemp;
	}
}

// 使用物品函数 0.枪 1.针 2.镜 3.酒 4.锯 5.逆转 6.手机 7.烟 8.药 9.铐
void UseItems(int items, int parameter)
{
	// 如果是查看道具介绍
	if (items == 99)
	{
		ItemsGuide();
		return;
	}
	// 开发者模式 - 查看弹匣
	if (items == 666)
	{
		PrintfCassError();
		return;
	}
	// 开发者模式 - 查看电脑记忆
	if (items == 250)
	{
		PrintfMachine();
		return;
	}
	// 检查物品剩余并减去使用物品
	if (items != 0)
	{
		if (WhoseTurn == 1)
		{
			if (PlayerItems[items - 1] <= 0)
			{
				printf("你没有这个物品");
				return;
			}
			else
			{
				PlayerItems[items - 1]--;
			}
		}
		else
		{
			MachineItems[items - 1]--;
		}
	}


	switch (items)
	{
		// 开枪
	case 0:
		UseGun(parameter);
		break;
		// 肾上腺素
	case 1:
		epinephrine(parameter);
		break;
		// 放大镜
	case 2:
		MagnifyingGlass();
		break;
		// 啤酒
	case 3:
		beer();
		break;
		// 手锯
	case 4:
		saw();
		break;
		// 逆转器
	case 5:
		inverter();
		break;
		// 一次性手机
	case 6:
		MobilePhone();
		break;
		// 香烟
	case 7:
		cigarette();
		break;
		// 过期药品
	case 8:
		ExpiredMedicine();
		break;
		// 手铐
	case 9:
		handcuffs();
		break;
	}
}

// 开枪函数
void UseGun(int who)
{
	printf("\n------------\n");
	// 玩家使用
	if (WhoseTurn == 1)
	{
		// 获取输入
		printf("\n你端起了面前的枪...\n");

	Retype2:
		printf("输入1对准自己脑门 输入2瞄准恶魔：");
		scanf("%d", &input);

		// 打自己
		if (input == 1)
		{
			printf("你深吸了一口气，将枪口对准自己...\n");

			if (cassette[WitchBullet] == 1)
			{
				cassette[WitchBullet] = 0;
				WitchBullet++;
				PlayerHP -= DamageValue;
				printf("砰！！！\n蠢货，你自己吃了一颗实弹\n");

				// 计算手铐
				if (HandcuffsInfor == 2)
				{
					printf("\n恶魔无法挣开手铐，现在还是你的回合");
					HandcuffsInfor = 0;
				}
				// 轮电脑
				else
				{
					// 等待回车
					getchar();
					getchar();
					printf("\n现在是恶魔的回合！");
					WhoseTurn = 2;
				}
			}
			else if (cassette[WitchBullet] == 2)
			{
				cassette[WitchBullet] = 0;
				WitchBullet++;
				printf("咔！\n运气不错，一颗虚弹\n");
			}
			else
			{
				PrintfCassError();
			}
		}
		// 打电脑
		else if (input == 2)
		{
			printf("你思索片刻，将枪口对准恶魔...\n");

			if (cassette[WitchBullet] == 1)
			{
				cassette[WitchBullet] = 0;
				WitchBullet++;
				MachineHP -= DamageValue;
				printf("砰！！！\n不错，你请恶魔吃了一颗实弹\n");

				// 计算手铐
				if (HandcuffsInfor == 2)
				{
					printf("\n恶魔无法挣开手铐，现在还是你的回合");
					HandcuffsInfor = 0;
				}
				// 轮电脑
				else
				{
					// 等待回车
					getchar();
					getchar();
					printf("\n现在是恶魔的回合！");
					WhoseTurn = 2;
				}
			}
			else if (cassette[WitchBullet] == 2)
			{
				cassette[WitchBullet] = 0;
				WitchBullet++;
				WhoseTurn = 2;
				printf("咔！\n坏了，一颗虚弹");
			}
			else
			{
				PrintfCassError();
			}
		}
		// 输入错误
		else
		{
			printf("输入有误！！");
			goto Retype2;
		}
	}
	// 电脑使用
	else
	{
		printf("恶魔一把抓住了眼前的枪！");
		// 打玩家
		if (who == 1)
		{
			printf("恶魔狂笑着，将枪口对准你...\n");

			if (cassette[WitchBullet] == 1)
			{
				cassette[WitchBullet] = 0;
				WitchBullet++;
				PlayerHP -= DamageValue;
				printf("砰！！！\n不好，你中弹了！\n");

				// 计算手铐
				if (HandcuffsInfor == 1)
				{
					printf("\n你无法挣开手铐，现在还是恶魔的回合");
					HandcuffsInfor = 0;
				}
				// 轮玩家
				else
				{
					// 等待回车
					getchar();
					printf("\n现在是你的回合！");
					WhoseTurn = 1;
				}
			}
			else if (cassette[WitchBullet] == 2)
			{
				cassette[WitchBullet] = 0;
				WitchBullet++;
				WhoseTurn = 1;
				printf("咔！\n运气不错，一颗虚弹\n恶魔愤怒地将枪扔给你");
			}
			else
			{
				PrintfCassError();
			}
		}
		// 打自己
		else
		{
			printf("恶魔眼中充满了疯狂，将枪口对准了自己丑陋的脑袋...\n");

			if (cassette[WitchBullet] == 1)
			{
				cassette[WitchBullet] = 0;
				WitchBullet++;
				MachineHP -= DamageValue;
				printf("砰！！！\n哈哈，恶魔给自己吃了一颗实弹\n");

				// 计算手铐
				if (HandcuffsInfor == 1)
				{
					printf("\n你无法挣开手铐，现在还是恶魔的回合");
					HandcuffsInfor = 0;
				}
				// 轮玩家
				else
				{
					// 等待回车
					getchar();
					printf("\n现在是你的回合！");
					WhoseTurn = 1;
				}
			}
			else if (cassette[WitchBullet] == 2)
			{
				cassette[WitchBullet] = 0;
				WitchBullet++;
				printf("咔！\n啊，一颗虚弹");
			}
			else
			{
				PrintfCassError();
			}
		}
	}

	// 伤害值加成清空
	DamageValue = 1;
}

// 1.肾上腺素 参数传物品的编号（从1开始）
void epinephrine(int items)
{
	// 玩家使用
	if (WhoseTurn == 1)
	{
	Retype1:

		printf("你使用了肾上腺素！\n请输入要偷取的道具（不能偷肾上腺素）：");
		scanf("%d", &input);
		// 输入超范围数字
		if (input <= 0 || input > 9)
		{
			printf("输入有误！！");
			goto Retype1;
		}
		if (MachineItems[input - 1] > 0 && input != 1)
		{
			MachineItems[input - 1]--;
			PlayerItems[input - 1]++;
			printf("你感到兴奋，你一跃而起，偷走了恶魔的");
			switch (input)
			{
			case 2:
				printf("放大镜");
				break;
			case 3:
				printf("啤酒");
				break;
			case 4:
				printf("手锯");
				break;
			case 5:
				printf("逆转器");
				break;
			case 6:
				printf("一次性手机");
				break;
			case 7:
				printf("香烟");
				break;
			case 8:
				printf("过期药品");
				break;
			case 9:
				printf("手铐");
				break;
			}
			printf("\n");
		}
		else if (input == 1)
		{
			printf("不能偷肾上腺素！！");
			goto Retype1; // 重新输入
		}
		else
		{
			printf("输入有误！！");
			goto Retype1; // 重新输入
		}
	}
	// 电脑使用（需要参数items）
	else
	{
		printf("恶魔将肾上腺素的针头扎进自己的身体\n");
		PlayerItems[items - 1]--;
		MachineItems[items - 1]++;
		printf("你看着他身体有些抽搐，却迅速略过桌面，偷走了你的");
		switch (items)
		{
		case 2:
			printf("放大镜");
			break;
		case 3:
			printf("啤酒");
			break;
		case 4:
			printf("手锯");
			break;
		case 5:
			printf("逆转器");
			break;
		case 6:
			printf("一次性手机");
			break;
		case 7:
			printf("香烟");
			break;
		case 8:
			printf("过期药品");
			break;
		case 9:
			printf("手铐");
			break;
		}
		printf("\n");
	}
}

// 2.放大镜 返回1为实弹 2为虚弹
void MagnifyingGlass(void)
{
	printf("\n------------\n");
	// 玩家使用
	if (WhoseTurn == 1)
	{
		printf("你使用了放大镜！\n你看清楚了...这发子弹是...");
		if (cassette[WitchBullet] == 1)
		{
			printf("实弹！");
		}
		else if (cassette[WitchBullet] == 2)
		{
			printf("虚弹！");
		}
		else
		{
			PrintfCassError();
		}
	}
	// 电脑使用
	else
	{
		printf("恶魔使用了放大镜...若有所思...");
		if (cassette[WitchBullet] == 1)
		{
			MachineMemory[WitchBullet] = 1;
		}
		else if (cassette[WitchBullet] == 2)
		{
			MachineMemory[WitchBullet] = 2;
		}
		else
		{
			PrintfCassError();
		}
	}
}

// 3.啤酒 退出子弹：1为实弹 2为虚弹
void beer(void)
{
	printf("\n------------\n");
	// 玩家使用
	if (WhoseTurn == 1)
	{
		printf("吨吨吨...你退出了一颗...");
		if (cassette[WitchBullet] == 1)
		{
			printf("实弹！");
			cassette[WitchBullet] = 0;
			WitchBullet++;
		}
		else if (cassette[WitchBullet] == 2)
		{
			printf("虚弹！");
			cassette[WitchBullet] = 0;
			WitchBullet++;
		}
		else
		{
			PrintfCassError();
		}
	}
	// 电脑使用
	else
	{
		printf("恶魔饮下了啤酒...退出了一颗...");
		if (cassette[WitchBullet] == 1)
		{
			printf("实弹！");
			cassette[WitchBullet] = 0;
			WitchBullet++;
		}
		else if (cassette[WitchBullet] == 2)
		{
			printf("虚弹！");
			cassette[WitchBullet] = 0;
			WitchBullet++;
		}
		else
		{
			PrintfCassError();
		}
	}
}

// 4.手锯
void saw(void)
{
	// 玩家使用
	if (WhoseTurn == 1)
	{
		printf("你拿起手锯，将枪管割断一截...\n现在这把枪看起来更有威力了");
	}
	// 电脑使用
	else
	{
		printf("恶魔抓起手锯，将枪管砍断一截...\n你感受到了危险...");
	}
	// 伤害值加成
	DamageValue++;
}

// 5.逆转器
void inverter(void)
{
	// 玩家使用
	if (WhoseTurn == 1)
	{
		printf("你拧动了逆转器！\n你感受到弹匣似乎发出了一些响声...");
	}
	// 电脑使用
	else
	{
		printf("恶魔敲打着逆转器！\n并对你露出了诡异的笑容...");
	}

	// 逆转子弹类型
	if (cassette[WitchBullet] == 1)
	{
		cassette[WitchBullet] = 2;
	}
	else if (cassette[WitchBullet] == 2)
	{
		cassette[WitchBullet] = 1;
	}
	else
	{
		PrintfCassError();
	}
}

// 6.一次性手机
void MobilePhone(void)
{
	// 手机信息缓存
	int PhoneInfor = (rand() % (RealBullet + VirtualBullet - 1 - WitchBullet)) + WitchBullet + 1;

	// 玩家使用
	if (WhoseTurn == 1)
	{
		printf("你打开了手机...\n看到一条来电...\n你按下接听...\n");
		printf("（嘘——仔细听清楚...）");
		getchar();
		printf("（弹匣中第 %d 发子弹是...", PhoneInfor + 1);
		if (cassette[PhoneInfor] == 1)
		{
			printf("实弹！）");
		}
		else if (cassette[PhoneInfor] == 2)
		{
			printf("虚弹！）");
		}
		else
		{
			PrintfCassError();
		}
		printf("\n砰！手机炸了，再也无法使用");
	}
	// 电脑使用
	else
	{
		printf("恶魔抓起手机...仔细地听着电话...\n");

		if (cassette[PhoneInfor] == 1 || cassette[PhoneInfor] == 2)
		{
			MachineMemory[PhoneInfor] = cassette[PhoneInfor];
		}
		else
		{
			PrintfCassError();
		}
		printf("恶魔狂笑不止，将手机掰成两段");
	}
}

// 7.香烟
void cigarette(void)
{
	// 玩家使用
	if (WhoseTurn == 1)
	{
		printf("你感觉压力倍增，便点了根烟...");
		if (PlayerHP < UpperLimitHP)
		{
			PlayerHP++;
		}
		printf("你感觉自己的状态恢复了不少");
	}
	// 电脑使用
	else
	{
		printf("恶魔熟练地点了根烟...\n烟雾缭绕，你看不清恶魔的表情...");
		if (MachineHP < UpperLimitHP)
		{
			MachineHP++;
		}
	}
}

// 8.过期药品
void ExpiredMedicine(void)
{
	// 药品概率缓存
	int Medicine = rand() % 10;

	// 玩家使用
	if (WhoseTurn == 1)
	{
		printf("\n你打开了一盒过期药品...\n你下定决心赌一把，将药全部倒进了嘴里...\n");

		// 40%概率回两点血
		if (Medicine <= 3)
		{
			PlayerHP += 2;
			// 不能超HP上限
			if (PlayerHP > UpperLimitHP)
			{
				PlayerHP = UpperLimitHP;
			}
			printf("哦，你觉得这盒药或许没问题\n你觉得自己好多了");
		}
		// 60%概率扣一滴血
		else
		{
			PlayerHP--;
			printf("呕！你狂吐不止\n你现在更虚弱了...");
		}
	}
	// 电脑使用
	else
	{
		printf("\n恶魔扯开过期药品的包装，将药全部倒进嘴里...\n");

		// 40%概率回两点血
		if (Medicine <= 3)
		{
			MachineHP += 2;
			// 不能超HP上限
			if (MachineHP > UpperLimitHP)
			{
				MachineHP = UpperLimitHP;
			}
			printf("恶魔抹了抹嘴角，露出邪恶的笑容...\n你感觉不对劲...");
		}
		// 60%概率扣一滴血
		else
		{
			MachineHP--;
			printf("恶魔扶着脑袋，发出啸叫...\n你松了口气");
		}
	}
}

// 9.手铐
void handcuffs(void)
{
	printf("\n------------\n");
	// 玩家使用
	if (WhoseTurn == 1)
	{
		printf("你拿起手铐，扔给恶魔\n");

		HandcuffsInfor = 2;
		printf("恶魔很不情愿地为自己戴上了手铐...");
	}
	// 电脑使用
	else
	{
		printf("恶魔将手铐丢给你\n");

		HandcuffsInfor = 1;
		printf("你戴上了手铐，额头开始冒汗...");
	}
}

// 刷新生命
void RefreshHP(void)
{
	// 生命上限（3点或4点）
	UpperLimitHP = rand() % 2 + 3;
	PlayerHP = UpperLimitHP;
	MachineHP = UpperLimitHP;
}

// 刷新物品
void RefreshItems(void)
{
	// 如果非第一小回合，清空物品
	if (TurnCounterB != 1)
	{
		for (int i = 0; i < 9; i++)
		{
			PlayerItems[i] = 0;
			MachineItems[i] = 0;
		}
	}

	// 物品数量 2件到4件
	int Items = 0;
	Items = rand() % 3 + 2;

	for (int i = 0; i < Items; i++)
	{
		PlayerItems[rand() % 9]++;
		MachineItems[rand() % 9]++;
	}
}

// 刷新回合
void RefreshTurn(void)
{
	printf("\n------------\n你还活着");
	// 第三小回合 大回合进一
	if (TurnCounterB == 3)
	{
		// 显示得分
		ScoreCalcu();
		TurnCounterB = 1;
		TurnCounterA++;
		printf("\n第 %d 局！\n", TurnCounterA);
	}
	else
	{
		TurnCounterB++;
		printf("\n下一回合！\n");
	}

	// HP统计清零
	WinHP = 0;
}

// 加分计算
void ScoreCalcu(void)
{
	// 计算玩家剩余物品数量
	int ItemsNum = 0;
	for (int i = 0; i < 9; i++)
	{
		ItemsNum += PlayerItems[i];
	}

	// 加分
	int points = (WinHP * 1000 + rand() % 100) + (ItemsNum * 1000 + rand() % 100);
	score += points;
	printf("这局游戏你赢了，得分增加 %d ！\n你的总分为：%d", points, score);
}

// 电脑决策
void MachineDeci(void)
{
	// 优先回血保证生存
	if (MachineHP < UpperLimitHP)
	{
		// 优先使用烟 注意注意！物品数组编号为物品编号 -1
		if (MachineItems[6] >= 1)
		{
			UseItems(7, 0);
		}
		// 用针偷烟
		else if (MachineItems[0] >= 1 && PlayerItems[6] >= 1)
		{
			UseItems(1, 7);
		}
		else
		{
			// 在极端失血情况下用药
			if (MachineHP == 1)
			{
				UseItems(8, 0);
			}
		}
	}
	// 用手机
	if (MachineItems[5] >= 1)
	{
		UseItems(6, 0);
	}
	// 有铐用铐
	// 先检查玩家是不是已经戴着铐了
	if (HandcuffsInfor != 1 && MachineItems[8] >= 1)
	{
		UseItems(9, 0);
	}
	// 开枪
	// 检查记忆中的下一发子弹类型
	// 如果是实弹
	else if (MachineMemory[WitchBullet] == 1)
	{
		// 检查能不能用锯
		if (MachineItems[3] >= 1)
		{
			UseItems(4, 0);
		}
		// 自己没有就偷玩家的
		else if (MachineItems[0] >= 1 && PlayerItems[3] >= 1)
		{
			UseItems(1, 4);
		}
		UseItems(0, 1);
	}
	// 如果是虚弹
	else if (MachineMemory[WitchBullet] == 2)
	{
		// 检查能不能用逆转器
		if (MachineItems[4] >= 1)
		{
			UseItems(5, 0);
		}
		// 自己没有就偷玩家的
		else if (MachineItems[0] >= 1 && PlayerItems[4] >= 1)
		{
			UseItems(1, 5);
		}
		// 再没有就打自己
		else
		{
			UseItems(0, 2);
		}
	}
	// 如果不清楚子弹类型
	else if (MachineMemory[WitchBullet] == 0)
	{
		// 刷新子弹记忆
		BulletMemory();
		// 检查能不能用放大镜
		if (MachineItems[1] >= 1)
		{
			UseItems(2, 0);
		}
		// 没有就检查下发子弹概率
		// 如果实弹概率不小则打玩家
		else if (RealBulletMem >= VirBulletMem - 1)
		{
			// 有锯用锯 没有就算了
			if (MachineItems[3] >= 1)
			{
				UseItems(4, 0);
			}
			else
			{
				UseItems(0, 1);
			}
		}
		else if (RealBulletMem < VirBulletMem - 1)
		{
			// 有酒用酒
			if (MachineItems[2] >= 1)
			{
				UseItems(3, 0);
			}
			// 没有就打自己
			else
			{
				UseItems(0, 2);
			}
		}
	}
}

// 剩余实弹记忆
void BulletMemory(void)
{
	RealBulletMem = 0;
	VirBulletMem = 0;
	for (int i = WitchBullet; i < RealBullet + VirtualBullet; i++)
	{
		if (cassette[i] == 1)
		{
			RealBulletMem++;
		}
		else if (cassette[i] == 2)
		{
			VirBulletMem++;
		}
		else
		{
			printf("Error: 记忆剩余子弹时弹匣读取出错！");
		}
	}
}

// 打印弹匣信息
void PrintfCassError(void)
{
	printf("\n弹匣信息：\n");
	printf("{");
	for (int i = 0; i < RealBullet + VirtualBullet; i++)
	{
		printf(" %d ", cassette[i]);
	}
	printf("}\nWitchBullet: %d", WitchBullet);
}

// 打印道具介绍
void ItemsGuide(void)
{
	printf("\n------------\n");
	printf("1.肾上腺素   - 偷取对方一件道具（不能偷肾上腺素）\n");
	printf("2.放大镜     - 查看当前子弹情况\n");
	printf("3.啤酒       - 退出当前子弹\n");
	printf("4.手锯       - 使枪能造成两点伤害（仅一次）\n");
	printf("5.逆转器     - 翻转当前子弹类型\n");
	printf("6.一次性手机 - 查看枪内随机一颗子弹的情况（无法预测当前子弹类型）\n");
	printf("7.香烟       - 恢复 1 点生命值\n");
	printf("8.过期药品   - 40%概率恢复 2 点生命值，60%概率扣除 1 点生命值\n");
	printf("9.手铐       - 跳过对方的一个回合\n");
}

// 开发者 - 查看电脑记忆
void PrintfMachine(void)
{
	printf("\n电脑记忆：\n");
	printf("{");
	for (int i = 0; i < RealBullet + VirtualBullet; i++)
	{
		printf(" %d ", MachineMemory[i]);
	}
	printf("}\nRealBulletMem: %d , VirBulletMem: %d", RealBulletMem, VirBulletMem);
}