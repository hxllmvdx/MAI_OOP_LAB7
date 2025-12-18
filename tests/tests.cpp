#include <fstream>
#include <gtest/gtest.h>
#include <memory>
#include <mutex>
#include <queue>

#include "../include/BattleVisitor.h"
#include "../include/ConsoleLoggerObserver.h"
#include "../include/DungeonEditor.h"
#include "../include/Elf.h"
#include "../include/Knight.h"
#include "../include/NPCFactory.h"
#include "../include/Rogue.h"

// Тесты для NPC
TEST(NPCTest, CreationAndBasicProperties) {
  Knight knight("Arthur", 50, 50);
  EXPECT_EQ(knight.get_name(), "Arthur");
  EXPECT_EQ(knight.get_x(), 50);
  EXPECT_EQ(knight.get_y(), 50);
  EXPECT_EQ(knight.get_type(), KNIGHT);
  EXPECT_TRUE(knight.is_alive());

  Rogue rogue("John", 25, 75);
  EXPECT_EQ(rogue.get_name(), "John");
  EXPECT_EQ(rogue.get_type(), ROGUE);
  EXPECT_TRUE(rogue.is_alive());

  Elf elf("Legolas", 75, 25);
  EXPECT_EQ(elf.get_name(), "Legolas");
  EXPECT_EQ(elf.get_type(), ELF);
  EXPECT_TRUE(elf.is_alive());
}

TEST(NPCTest, KillMethod) {
  Knight knight("Arthur", 10, 10);
  EXPECT_TRUE(knight.is_alive());
  knight.kill();
  EXPECT_FALSE(knight.is_alive());
}

TEST(NPCTest, MoveWithinBounds) {
  Rogue rogue("John", 50, 50);

  // Проверяем, что NPC не выходит за границы карты (0-99)
  for (int i = 0; i < 100; ++i) {
    int old_x = rogue.get_x();
    int old_y = rogue.get_y();

    rogue.move_random();

    int new_x = rogue.get_x();
    int new_y = rogue.get_y();

    EXPECT_GE(new_x, 0);
    EXPECT_LE(new_x, 99);
    EXPECT_GE(new_y, 0);
    EXPECT_LE(new_y, 99);

    // NPC не должен двигаться далеко за один шаг
    int dx = std::abs(new_x - old_x);
    int dy = std::abs(new_y - old_y);
    EXPECT_LE(dx, rogue.get_move_distance());
    EXPECT_LE(dy, rogue.get_move_distance());
  }
}

TEST(NPCTest, SetPosition) {
  Knight knight("Arthur", 0, 0);
  knight.set_position(10, 20);
  EXPECT_EQ(knight.get_x(), 10);
  EXPECT_EQ(knight.get_y(), 20);
}

TEST(NPCTest, MoveDistances) {
  Knight knight("Arthur", 0, 0);
  EXPECT_EQ(knight.get_move_distance(), 30);
  EXPECT_EQ(knight.get_kill_distance(), 10);

  Rogue rogue("John", 0, 0);
  EXPECT_EQ(rogue.get_move_distance(), 10);
  EXPECT_EQ(rogue.get_kill_distance(), 10);

  Elf elf("Legolas", 0, 0);
  EXPECT_EQ(elf.get_move_distance(), 10);
  EXPECT_EQ(elf.get_kill_distance(), 50);
}

TEST(NPCTest, RollDiceRange) {
  Knight knight("Arthur", 0, 0);

  // Проверяем, что бросок кубика в пределах 1-6
  for (int i = 0; i < 100; ++i) {
    int roll = knight.roll_dice();
    EXPECT_GE(roll, 1);
    EXPECT_LE(roll, 6);
  }
}

// Тесты для NPCFactory
TEST(NPCFactoryTest, CreateDifferentTypes) {
  NPCFactory factory;

  auto knight = factory.create(KNIGHT, "Arthur", 10, 20);
  EXPECT_NE(knight, nullptr);
  EXPECT_EQ(knight->get_type(), KNIGHT);
  EXPECT_EQ(knight->get_name(), "Arthur");

  auto rogue = factory.create(ROGUE, "John", 30, 40);
  EXPECT_NE(rogue, nullptr);
  EXPECT_EQ(rogue->get_type(), ROGUE);

  auto elf = factory.create(ELF, "Legolas", 50, 60);
  EXPECT_NE(elf, nullptr);
  EXPECT_EQ(elf->get_type(), ELF);
}

TEST(NPCFactoryTest, LoadFromString) {
  NPCFactory factory;

  auto knight = factory.load("KNIGHT Arthur 10 20");
  EXPECT_NE(knight, nullptr);
  EXPECT_EQ(knight->get_type(), KNIGHT);
  EXPECT_EQ(knight->get_name(), "Arthur");
  EXPECT_EQ(knight->get_x(), 10);
  EXPECT_EQ(knight->get_y(), 20);

  auto rogue = factory.load("ROGUE John 30 40");
  EXPECT_NE(rogue, nullptr);
  EXPECT_EQ(rogue->get_type(), ROGUE);

  auto elf = factory.load("ELF Legolas 50 60");
  EXPECT_NE(elf, nullptr);
  EXPECT_EQ(elf->get_type(), ELF);
}

TEST(NPCFactoryTest, InvalidLoadThrows) {
  NPCFactory factory;

  EXPECT_THROW(factory.load(""), std::runtime_error);
  EXPECT_THROW(factory.load("UNKNOWN_TYPE Test 10 20"), std::invalid_argument);
  EXPECT_THROW(factory.load("KNIGHT Arthur x y"), std::runtime_error);
}

// Тесты для DungeonEditor
class DungeonEditorTest : public ::testing::Test {
protected:
  void SetUp() override {
    editor = std::make_unique<DungeonEditor>();
    consoleLogger = std::make_shared<ConsoleLoggerObserver>();
    editor->attach(consoleLogger);
  }

  void TearDown() override {
    std::remove("test_save.txt");
    std::remove("test_load.txt");
  }

  std::unique_ptr<DungeonEditor> editor;
  std::shared_ptr<ConsoleLoggerObserver> consoleLogger;
};

TEST_F(DungeonEditorTest, AddNPCValid) {
  editor->add_npc(KNIGHT, "Arthur", 10, 20);
  editor->add_npc(ROGUE, "John", 30, 40);
  editor->add_npc(ELF, "Legolas", 50, 60);

  // Проверяем через print_npcs_stats
  EXPECT_NO_THROW(editor->print_npcs_stats());
}

TEST_F(DungeonEditorTest, AddNPCInvalidCoordinates) {
  editor->add_npc(KNIGHT, "Arthur", -10, 20); // x < 0
  editor->add_npc(ROGUE, "John", 30, 150);    // y > 100

  // Эти NPC не должны быть добавлены, но программа не падает
  EXPECT_NO_THROW(editor->print_npcs_stats());
}

TEST_F(DungeonEditorTest, AddNPCDuplicateName) {
  editor->add_npc(KNIGHT, "Arthur", 10, 20);
  editor->add_npc(ROGUE, "Arthur", 30, 40); // Дубликат имени

  // Второй NPC не должен быть добавлен
  EXPECT_NO_THROW(editor->print_npcs_stats());
}

TEST_F(DungeonEditorTest, SaveAndLoad) {
  editor->add_npc(KNIGHT, "Arthur", 10, 20);
  editor->add_npc(ROGUE, "John", 30, 40);
  editor->add_npc(ELF, "Legolas", 50, 60);

  EXPECT_NO_THROW(editor->save_to_file("test_save.txt"));

  // Проверяем, что файл создан
  std::ifstream file("test_save.txt");
  EXPECT_TRUE(file.is_open());
  file.close();

  // Создаем новый редактор и загружаем
  DungeonEditor editor2;
  EXPECT_NO_THROW(editor2.load_from_file("test_save.txt"));
  EXPECT_NO_THROW(editor2.print_npcs_stats());
}

TEST_F(DungeonEditorTest, GenerateRandomNPCs) {
  editor->generate_random_npcs(10);
  EXPECT_NO_THROW(editor->print_npcs_stats());
}

TEST_F(DungeonEditorTest, RemoveDeadNPCs) {
  editor->add_npc(KNIGHT, "Arthur", 10, 20);
  editor->add_npc(ROGUE, "John", 30, 40);

  // Убиваем одного NPC
  auto &npcs = editor->get_npcs_ref();
  if (!npcs.empty()) {
    npcs[0]->kill();
  }

  // Удаляем мертвых
  editor->remove_dead_npcs();
  EXPECT_NO_THROW(editor->print_npcs_stats());
}

// Обновленные тесты для BattleVisitor с новым конструктором
TEST(BattleVisitorTest, KnightFindsEnemy) {
  DungeonEditor editor;
  editor.add_npc(KNIGHT, "Arthur", 0, 0);
  editor.add_npc(ROGUE, "John", 5, 0); // На расстоянии 5 (меньше 10)

  auto &npcs = editor.get_npcs_ref();

  // Создаем необходимые объекты для BattleVisitor
  std::queue<FightTask> fight_queue;
  std::mutex queue_mutex;
  std::mutex cout_mutex;

  BattleVisitor bv(npcs, 10, fight_queue, queue_mutex, cout_mutex);

  // Рыцарь должен найти врага и добавить задачу в очередь
  npcs[0]->accept(bv);

  // Проверяем, что задача добавилась в очередь
  {
    std::lock_guard<std::mutex> lock(queue_mutex);
    EXPECT_EQ(fight_queue.size(), 1);
  }
}

TEST(BattleVisitorTest, RogueFindsEnemy) {
  DungeonEditor editor;
  editor.add_npc(ROGUE, "John", 0, 0);
  editor.add_npc(ELF, "Legolas", 5, 0); // На расстоянии 5 (меньше 10)

  auto &npcs = editor.get_npcs_ref();

  std::queue<FightTask> fight_queue;
  std::mutex queue_mutex;
  std::mutex cout_mutex;

  BattleVisitor bv(npcs, 10, fight_queue, queue_mutex, cout_mutex);

  // Разбойник должен найти врага
  npcs[0]->accept(bv);

  {
    std::lock_guard<std::mutex> lock(queue_mutex);
    EXPECT_EQ(fight_queue.size(), 1);
  }
}

TEST(BattleVisitorTest, ElfFindsEnemy) {
  DungeonEditor editor;
  editor.add_npc(ELF, "Legolas", 0, 0);
  editor.add_npc(KNIGHT, "Arthur", 40, 0); // На расстоянии 40 (меньше 50)

  auto &npcs = editor.get_npcs_ref();

  std::queue<FightTask> fight_queue;
  std::mutex queue_mutex;
  std::mutex cout_mutex;

  BattleVisitor bv(npcs, 50, fight_queue, queue_mutex, cout_mutex);

  // Эльф должен найти врага
  npcs[0]->accept(bv);

  {
    std::lock_guard<std::mutex> lock(queue_mutex);
    EXPECT_EQ(fight_queue.size(), 1);
  }
}

TEST(BattleVisitorTest, NoEnemyIfTooFar) {
  DungeonEditor editor;
  editor.add_npc(KNIGHT, "Arthur", 0, 0);
  editor.add_npc(ROGUE, "John", 20, 0); // На расстоянии 20 (больше 10)

  auto &npcs = editor.get_npcs_ref();

  std::queue<FightTask> fight_queue;
  std::mutex queue_mutex;
  std::mutex cout_mutex;

  BattleVisitor bv(npcs, 10, fight_queue, queue_mutex, cout_mutex);

  // Рыцарь НЕ должен найти врага (слишком далеко)
  npcs[0]->accept(bv);

  {
    std::lock_guard<std::mutex> lock(queue_mutex);
    EXPECT_EQ(fight_queue.size(), 0);
  }
}

TEST(BattleVisitorTest, NoEnemyIfWrongType) {
  DungeonEditor editor;
  editor.add_npc(KNIGHT, "Arthur", 0, 0);
  editor.add_npc(ELF, "Legolas", 5,
                 0); // На расстоянии 5, но рыцарь не может убить эльфа

  auto &npcs = editor.get_npcs_ref();

  std::queue<FightTask> fight_queue;
  std::mutex queue_mutex;
  std::mutex cout_mutex;

  BattleVisitor bv(npcs, 10, fight_queue, queue_mutex, cout_mutex);

  // Рыцарь НЕ должен найти врага (неправильный тип)
  npcs[0]->accept(bv);

  {
    std::lock_guard<std::mutex> lock(queue_mutex);
    EXPECT_EQ(fight_queue.size(), 0);
  }
}

TEST(BattleVisitorTest, DeadNPCsDontFight) {
  DungeonEditor editor;
  editor.add_npc(KNIGHT, "Arthur", 0, 0);
  editor.add_npc(ROGUE, "John", 5, 0);

  auto &npcs = editor.get_npcs_ref();

  // Убиваем рыцаря
  npcs[0]->kill();

  std::queue<FightTask> fight_queue;
  std::mutex queue_mutex;
  std::mutex cout_mutex;

  BattleVisitor bv(npcs, 10, fight_queue, queue_mutex, cout_mutex);

  // Мертвый рыцарь не должен сражаться
  npcs[0]->accept(bv);

  {
    std::lock_guard<std::mutex> lock(queue_mutex);
    EXPECT_EQ(fight_queue.size(), 0);
  }
}

// Тесты для движения и расстояний
TEST(MovementTest, DistanceCalculation) {
  Knight knight("Arthur", 0, 0);
  Rogue rogue("John", 3, 4);

  // Расстояние должно быть 5 (3-4-5 треугольник)
  int dx = knight.get_x() - rogue.get_x();
  int dy = knight.get_y() - rogue.get_y();
  int distance = static_cast<int>(std::sqrt(dx * dx + dy * dy));

  EXPECT_EQ(distance, 5);
}

TEST(MovementTest, MoveRandomStaysInBounds) {
  Rogue rogue("John", 0, 0);

  // Многократно двигаем NPC
  for (int i = 0; i < 1000; ++i) {
    rogue.move_random();

    int x = rogue.get_x();
    int y = rogue.get_y();

    EXPECT_GE(x, 0);
    EXPECT_LE(x, 99);
    EXPECT_GE(y, 0);
    EXPECT_LE(y, 99);
  }
}

TEST(MovementTest, DeadNPCsDontMove) {
  Knight knight("Arthur", 50, 50);
  knight.kill();

  int initial_x = knight.get_x();
  int initial_y = knight.get_y();

  knight.move_random();

  // Мертвый NPC не должен двигаться
  EXPECT_EQ(knight.get_x(), initial_x);
  EXPECT_EQ(knight.get_y(), initial_y);
}

// Упрощенный интеграционный тест без start_battle
TEST(IntegrationTest, BasicFunctionality) {
  DungeonEditor editor;

  // Создаем разных NPC
  editor.add_npc(KNIGHT, "Arthur1", 10, 10);
  editor.add_npc(KNIGHT, "Arthur2", 90, 90);
  editor.add_npc(ROGUE, "John1", 15, 15);
  editor.add_npc(ROGUE, "John2", 85, 85);
  editor.add_npc(ELF, "Legolas1", 20, 20);
  editor.add_npc(ELF, "Legolas2", 80, 80);

  // Сохраняем начальное состояние
  EXPECT_NO_THROW(editor.save_to_file("test_integration.txt"));

  // Проверяем статистику
  EXPECT_NO_THROW(editor.print_npcs_stats());

  std::remove("test_integration.txt");
}

TEST(IntegrationTest, ObserverPattern) {
  DungeonEditor editor;

  auto console_logger = std::make_shared<ConsoleLoggerObserver>();
  editor.attach(console_logger);

  // Событие должно быть отправлено наблюдателю
  EXPECT_NO_THROW(editor.log_event("Test event"));

  editor.detach(console_logger);
}

// Тесты для граничных случаев
TEST(BoundaryTest, MapBoundaries) {
  Knight knight("Arthur", 0, 0);

  // Движение от границы
  for (int i = 0; i < 100; ++i) {
    knight.move_random();
    EXPECT_GE(knight.get_x(), 0);
    EXPECT_LE(knight.get_x(), 99);
    EXPECT_GE(knight.get_y(), 0);
    EXPECT_LE(knight.get_y(), 99);
  }
}

TEST(BoundaryTest, ExtremeCoordinates) {
  DungeonEditor editor;

  // Координаты на границах
  editor.add_npc(KNIGHT, "Arthur1", 0, 0);
  editor.add_npc(KNIGHT, "Arthur2", 100, 100);
  editor.add_npc(ROGUE, "John", 50, 50);

  // Не должно быть падений
  EXPECT_NO_THROW(editor.print_npcs_stats());
}

// Тесты для паттерна Visitor
TEST(VisitorPatternTest, DoubleDispatch) {
  Knight knight("Arthur", 0, 0);
  Rogue rogue("John", 5, 0);

  DungeonEditor editor;
  editor.add_npc(KNIGHT, "Arthur", 0, 0);
  editor.add_npc(ROGUE, "John", 5, 0);

  auto &npcs = editor.get_npcs_ref();

  std::queue<FightTask> fight_queue;
  std::mutex queue_mutex;
  std::mutex cout_mutex;

  BattleVisitor bv(npcs, 10, fight_queue, queue_mutex, cout_mutex);

  // Проверяем, что double dispatch работает
  EXPECT_NO_THROW(knight.accept(bv));
  EXPECT_NO_THROW(rogue.accept(bv));
}

// Тесты для логирования
TEST(LoggingTest, ConsoleLogger) {
  ConsoleLoggerObserver logger;

  // Не должно быть исключений
  EXPECT_NO_THROW(logger.update("Test log message"));
}

// Тесты для кубиков
TEST(DiceTest, FairDistribution) {
  Knight knight("Arthur", 0, 0);

  std::array<int, 7> counts = {0}; // индексы 1-6

  // Бросаем кубик много раз
  for (int i = 0; i < 10000; ++i) {
    int roll = knight.roll_dice();
    EXPECT_GE(roll, 1);
    EXPECT_LE(roll, 6);
    counts[roll]++;
  }

  // Проверяем, что все значения выпадают (не строго равномерно, но хотя бы раз)
  for (int i = 1; i <= 6; ++i) {
    EXPECT_GT(counts[i], 0) << "Значение " << i << " ни разу не выпало";
  }
}

int main(int argc, char **argv) {
  ::testing::InitGoogleTest(&argc, argv);
  return RUN_ALL_TESTS();
}
