#include "Bot.h"

#include <iostream>

Bot::Bot(int t_id) : m_id{t_id}
{
	std::cout << "+ Bot " << m_id << '\n';
}

Bot::~Bot()
{
	std::cout << "- Bot " << m_id << '\n';
}

int Bot::id() const
{
	return m_id;
}

void Bot::setPartner(std::weak_ptr<Bot> t_partner)
{
	m_partner = t_partner;
}

int Bot::partnerId() const
{
	std::shared_ptr<Bot> partner{m_partner.lock()};
	if (partner)
	{
		return partner->id();
	}

	return -1;
}
