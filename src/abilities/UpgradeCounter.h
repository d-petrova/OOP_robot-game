#ifndef UPGRADE_COUNTER_H
#define UPGRADE_COUNTER_H

class UpgradeCounter {
public:
	bool increase();
	bool can_increase() const;
	int get_count() const;

private:
	static constexpr int kMaxCount = 3;
	int count_ = 0;
};

#endif