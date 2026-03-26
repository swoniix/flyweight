#include <iostream>
#include <string>
using namespace std;
class MilitaryUnit
{
protected:
  string image;
  int speed;
  int power;

public:
  MilitaryUnit(string img, int spd, int pwr)
  {
    image = img;
    speed = spd;
    power = pwr;
  }
  virtual void Show(int x, int y)
  {
    cout << image << "\n Speed: " << speed << "\n  Power: " << power << "\n Position: (" << x << ", " << y << ")" << "\n\n";
  }
  virtual ~MilitaryUnit() {}
};
class LightInfantry : public MilitaryUnit
{
public:
  LightInfantry() : MilitaryUnit("Light Infantry", 20, 10) {}
};
class TransportVehicle : public MilitaryUnit
{
public:
  TransportVehicle() : MilitaryUnit("Transport Vehicle", 70, 0) {}
};
class HeavyGroundEquipment : public MilitaryUnit
{
public:
  HeavyGroundEquipment() : MilitaryUnit("Heavy Ground Equipment", 15, 150) {}
};
class LightGroundEquipment : public MilitaryUnit
{
public:
  LightGroundEquipment() : MilitaryUnit("Light Ground Equipment", 50, 30) {}
};
class Aircraft : public MilitaryUnit
{
public:
  Aircraft() : MilitaryUnit("Aircraft", 300, 100) {}
};
class UnitFactory
{
private:
  MilitaryUnit *units[5];

public:
  UnitFactory()
  {
    for (int i = 0; i < 5; i++)
    {
      units[i] = NULL;
    }
  }
  MilitaryUnit *GetUnit(int type)
  {
    if (type == 1)
    {
      if (units[0] == NULL)
        units[0] = new LightInfantry();
      return units[0];
    }
    else if (type == 2)
    {
      if (units[1] == NULL)
        units[1] = new TransportVehicle();
      return units[1];
    }
    else if (type == 3)
    {
      if (units[2] == NULL)
        units[2] = new HeavyGroundEquipment();
      return units[2];
    }
    else if (type == 4)
    {
      if (units[3] == NULL)
        units[3] = new LightGroundEquipment();
      return units[3];
    }
    else if (type == 5)
    {
      if (units[4] == NULL)
        units[4] = new Aircraft();
      return units[4];
    }
    return NULL;
  }
  ~UnitFactory()
  {
    for (int i = 0; i < 5; i++)
    {
      if (units[i] != NULL)
      {
        delete units[i];
      }
    }
  }
};
class BaseContext
{
private:
  MilitaryUnit *unit;
  int x;
  int y;

public:
  BaseContext(MilitaryUnit *u, int posX, int posY)
  {
    unit = u;
    x = posX;
    y = posY;
  }
  void Show()
  {
    if (unit != NULL)
    {
      unit->Show(x, y);
    }
  }
};
int main()
{
  UnitFactory factory;
  BaseContext *militaryBase[10];
  int count = 0;
  militaryBase[count++] = new BaseContext(factory.GetUnit(1), 10, 15);
  militaryBase[count++] = new BaseContext(factory.GetUnit(1), 12, 16);
  militaryBase[count++] = new BaseContext(factory.GetUnit(5), 100, 200);
  militaryBase[count++] = new BaseContext(factory.GetUnit(5), 150, 220);
  militaryBase[count++] = new BaseContext(factory.GetUnit(3), 40, 50);
  militaryBase[count++] = new BaseContext(factory.GetUnit(2), 5, 5);
  militaryBase[count++] = new BaseContext(factory.GetUnit(4), 80, 90);
  for (int i = 0; i < count; i++)
  {
    militaryBase[i]->Show();
  }
  for (int i = 0; i < count; i++)
  {
    delete militaryBase[i];
  }
}