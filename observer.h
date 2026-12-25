#pragma once

class IObserver {
public:
	virtual ~IObserver() = default;
	virtual void render() const = 0;
};
