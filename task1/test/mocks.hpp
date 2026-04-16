#pragma once
#include <gmock/gmock.h>

#include <optional>
#include <string>

import TicketMachine.Ticket;
import TicketMachine.Order;
import TicketMachine.Pool;
import TicketMachine.TicketFactory;
import TicketMachine.ReservationManager;
import TicketMachine.ChangeCalculator;
import TicketMachine.CoinRegister;
import TicketMachine.Common;
import TicketMachine.Pricing;

namespace ticket::test {

class MockTicketPool : public ITicketPool {
 public:
  MOCK_METHOD(bool, take, (), (override));
  MOCK_METHOD(void, release, (), (override));
  MOCK_METHOD(int, available, (), (const, override));
};

class MockTicketFactory : public ITicketFactory {
 public:
  MOCK_METHOD(Ticket, create, (const TicketOrder&), (override));
};

class MockChangeCalculator : public IChangeCalculator {
 public:
  MOCK_METHOD(bool, tryCompute, (int, const Denominations&, Denominations&),
              (const, override));
};

class MockIDGenerator : public IIDGenerator {
 public:
  MOCK_METHOD(std::string, generate, (const std::string&), (override));
};

class MockClock : public IClock {
 public:
  MOCK_METHOD(TimePoint, now, (), (const, override));
};

class MockPricing : public IPricingStrategy {
 public:
  MOCK_METHOD(double, priceFor, (TicketType), (const, override));
  MOCK_METHOD(int, priceCentsFor, (TicketType), (const, override));
};

}  // namespace ticket::test
