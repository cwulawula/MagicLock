#include <iostream>


// （因为洛洛洛还没有接触更多，我尽量只用c的语法。涉及到一点点c++的我会在旁解释，你学过c就可以解谜了。）
// 
//	当你的精神力探查到这个法阵的内部，
//	你认出了这种封印法阵。
//	你在图书馆对各种领域都有过一定的研究，勉强还算记得这种结构。
// 
//	这是一种标准符文锁封印，遵循符文魔法协会制定的架设标准。
//	标准规定，锁的设计要求做到——
//		使用者输入密钥，法阵运转如果成功解锁，将触发"unlocked."
//		如果触发"nothing happened."  可能是封印缺少魔力量无法启动，可能是输入内容没有对应的魔素排列被直符文视为风吹草动的自然魔力流变化。
//		如果激发紊乱魔力流，会对你造成伤害。
// 
//  你不想找密码，你需要使用精神力探查以下法阵，进行硬性回溯分析，得到密码。
//  最后再从正面输入密码。

#define MagicRoadDebug 0

struct MagicQueue {
	MagicQueue() = delete;
	MagicQueue(int n)
	{
		m_data = (int*)malloc((n + 1) * sizeof(int));
		m_position_start = 0;
		m_position_end = 0;
		m_size = n + 1;
	}
	~MagicQueue()
	{
		delete[] m_data;
	}

	bool Empty()const 
	{
		return m_position_start == m_position_end;
	}
	void Add(int InValue) 
	{
		if (m_position_end + 1 == m_position_start) {
#if MagicRoadDebug
			std::cout << "full.\n";
#endif
			return;
		}
		if (m_position_end == m_size - 1) {
			if (m_position_start == 0) {
#if MagicRoadDebug
				std::cout << "full.\n";
#endif
				return;
			}
			m_data[m_position_end] = InValue;
			m_position_end = 0;
		}
		else {
			m_data[m_position_end] = InValue;
			m_position_end++;
		}
	}
	int Get() {
		if (Empty()) {
#if MagicRoadDebug
			std::cout << "empty.\n";
#endif
			return -1;
		}
		if (m_position_start == m_size - 1) {
			m_position_start = 0;
			return m_data[m_size - 1];
		}
		else {
			return m_data[m_position_start++];
		}
	}
	int Pop() {
		if (Empty()) {
#if MagicRoadDebug
			std::cout << "empty.\n";
#endif
			return -1;
		}
		if (m_position_end == 0) {
			m_position_end = m_size - 1;
			return m_data[0];
		}
		else {
			return m_data[--m_position_end];
		}
	}

	int* m_data;
	int m_position_start, m_position_end, m_size;
};

struct MagicMatix {
	int x1,x2,y1,y2;
	MagicMatix(int InputCode) {
		y2 = InputCode % 10;
		InputCode /= 10;
		y1 = InputCode % 10;
		InputCode /= 10;
		x2 = InputCode % 10;
		InputCode /= 10;
		x1 = InputCode % 10;
	}

	int TotalValue()const {
		return x1 * y2 - x2 * y1;
	}
};


int UpMagicLevel(int n) 
{
	if (n < 1) return -1;

	int* dp = (int*)calloc(n + 1, sizeof(int));
	dp[0] = 1;

	for (int i = 1; i <= n; i++) {
		for (int j = 1; j <= 4; j++) {
				if (i - j >= 0) dp[i] += dp[i - j];
		}
	}

	return dp[n];
	/*
		你遇到一个很奇特的阵列，法阵的阵压强度最终需要这个核心阵列的结果。
		你记得法阵的抬升手法：
			抬升时会因为强度限制存在单次最高抬升层数。eg如最高抬升层数为2，则存在“一下抬升1层”、“一下抬升2层”两种单次抬升层数。
			每次抬升一定不可以沿用以前用过的抬升路径。eg不同的抬升路径：1221和1212。（数字代表每一步的抬升层数）
			每一次抵达最高层，成功抬升，会给阵压强度增加一点。
			符文魔法使用协会标准符文，最终一定可以达到最大阵压强度。
		你需要利用最终阵压强度反向推导出抬升层数。
	*/
}

inline int GetBin(int x) {
	MagicQueue q(8);
	q.Add(x % 2);
	while (x>1) {
		x /= 2;
		q.Add(x % 2);
	}
	int result =q.Pop();
	while (!q.Empty()) {
		result *= 10;
		result += q.Pop();
	}
	return result;
}

int main()
{
	int InputCode = 0;
	scanf_s("%d", &InputCode);

	if (InputCode < 0 || InputCode > 9999) 
	{
		printf("nothing happened.");
		return 1;
	}

	MagicMatix matix(InputCode);

	MagicQueue FrameRoad(9);
	MagicQueue ResultRoad(9);

	int SumRoads = matix.x1 + matix.x2 + matix.y1 + matix.y2;

	for (int temp = (matix.x1 + matix.y2)/2 << matix.x2, i = 6; i > 0; temp++, i--) {
		FrameRoad.Add(temp);
	}
	ResultRoad.Add(FrameRoad.Pop());
	ResultRoad.Add(GetBin((++SumRoads) & 7));
	ResultRoad.Add(UpMagicLevel((matix.x1 + matix.y2 + 1)/2));
	ResultRoad.Add(GetBin((++SumRoads) & 7));
	ResultRoad.Add(FrameRoad.Get() - 13);
	ResultRoad.Add(FrameRoad.Get() - 6);
	ResultRoad.Add(FrameRoad.Pop() - 15);
	ResultRoad.Add((matix.TotalValue()+2)*2);
	ResultRoad.Add(matix.TotalValue()-2);
	
	for (int i = 0; i < 9; i++) {
		printf("%c", ResultRoad.Get());
	}

	printf("\n");
	std::cin.get();
	std::cin.get();
	return 1;
}
