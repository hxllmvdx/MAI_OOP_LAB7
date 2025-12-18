#include "../include/ConsoleLoggerObserver.h"
#include "../include/DungeonEditor.h"
#include "../include/FileLoggerObserver.h"
#include "../include/GameManager.h"

#include <iostream>
#include <memory>

int main() {
  std::cout << "=== Запуск редактора подземелья ===" << std::endl;
  std::cout << "Игра будет длиться 30 секунд" << std::endl;

  DungeonEditor editor;

  auto console_logger = std::make_shared<ConsoleLoggerObserver>();
  auto file_logger = std::make_shared<FileLoggerObserver>("battle_log.txt");

  editor.attach(console_logger);
  editor.attach(file_logger);

  std::cout << "\n--- Генерация 50 случайных NPC ---" << std::endl;
  editor.generate_random_npcs(50);

  std::cout << "\n--- Начальное состояние ---" << std::endl;
  editor.print_npcs_stats();

  std::cout << "\n--- Запуск игры (30 секунд) ---" << std::endl;
  std::cout << "Карта будет обновляться каждую секунду" << std::endl;
  std::cout << "Бои будут происходить с использованием кубиков" << std::endl;

  GameManager game(editor);
  game.run_for_seconds(30);

  std::cout << "\n--- Игра завершена ---" << std::endl;
  std::cout << "Список выживших NPC:" << std::endl;
  editor.print_npcs();

  std::cout << "\n--- Сохранение результата ---" << std::endl;
  editor.save_to_file("result_npcs.txt");
  std::cout << "Результат сохранён в 'result_npcs.txt'" << std::endl;

  std::cout << "\n=== Завершение работы редактора ===" << std::endl;
  return 0;
}
