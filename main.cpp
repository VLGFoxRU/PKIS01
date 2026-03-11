/**
 * \file
 * \brief    Консольное приложение для обработки текстовых файлов с подсчетом слов.
 * \author   Буров М.А.
 * \abstract ПР1
 *
 * Программа принимает путь к файлу и слово для поиска, выводит общее
 * количество слов в файле и количество вхождений заданного слова.
 * Реализована система владения (данные хранятся как член класса) и заимствования
 * (передача по константной ссылке). */

#include <QCoreApplication>
#include <QFile>
#include <QDebug>
#include <QRegularExpression>

/// Класс для хранения содержимого файла.
/** Демонстрирует принцип владения: объект класса владеет строкой с текстом файла.
 *  Доступ к данным осуществляется по константной ссылке (заимствование). */
class FileData
{
public:

  /// Конструктор.
  FileData() = default;

  /// Загрузить содержимое файла.
  /** \param [in] filePath Путь к файлу.
   *  \return \c true, если файл успешно загружен. */
  bool loadFromFile(const QString& filePath)
  {
    QFile file(filePath);
    if (!file.open(QIODevice::ReadOnly | QIODevice::Text)) {
      qDebug() << "Ошибка открытия файла:" << filePath;
      return false;
    }

    QTextStream stream(&file);
    m_content = stream.readAll();   // копирование данных во владение объекта
    file.close();
    return true;
  }

  /// Получить константную ссылку на содержимое файла.
  /** \return Ссылка на QString с текстом. */
  const QString& content() const {
    return m_content;
  }

  /// Проверить содержимое файла.
  /** \return \c true, если содержимое отсутствует. */
  bool isEmpty() const {
    return m_content.isEmpty();
  }

private:
  QString m_content; ///< Содержимое файла.

};

/// Класс для работы с текстом.
/** Включает функции для подсчета общего количества слов и поиска слова в тексте. */
class WordCounter
{
public:

  /// Подсчитать общее количество слов в тексте файла.
  /** \param [in] text Текст файла.
   *  \return Количество слов (разделение пробелами). */
  static int countTotalWords ( const QString& text ) {
    if (text.isEmpty()) return 0;
    QStringList words = text.split(QRegularExpression("\\s+"), QString::SkipEmptyParts);
    return words.size();
  }

  /// Подсчитать количество вхождений слова в тексте файла.
  /** \param [in] text Текст файла.
   *  \param [in] word Слово для поиска.
   *  \return Количество слов (разделение пробелами). */
  static int searchWord(const QString& text, const QString& word) {
    if (text.isEmpty() || word.isEmpty()) return 0;

    QRegularExpression re(QRegularExpression::escape(word),
                          QRegularExpression::CaseInsensitiveOption);
    int count = 0;
    QRegularExpressionMatchIterator it = re.globalMatch(text);
    while (it.hasNext()) {
        it.next();
        ++count;
    }
    return count;
  }

private:
  // Запрещаем создание экземпляров класса
  WordCounter() = delete;
};


int main(int argc, char *argv[]) {
  QCoreApplication app(argc, argv);
  QStringList args = app.arguments();

  // Проверка наличия необходимых аргументов
  if (args.size() < 3) {
      qDebug() << "Использование: " << args[0]
                << " <путь_к_файлу> <слово_для_поиска>";
      return 1;
  }

  QString filePath = args[1];
  QString searchWord = args[2];

  // Создаём объект FileData, который будет владеть содержимым файла
  FileData fileData;
  if (!fileData.loadFromFile(filePath)) {
      return 1;   // Ошибка уже выведена в loadFromFile
  }

  // Заимствование содержимого через константную ссылку
  const QString& content = fileData.content();

  int totalWords = WordCounter::countTotalWords(content);
  int occurrences = WordCounter::searchWord(content, searchWord);

  // Вывод результатов
  qDebug() << "Общее количество слов в файле: " << totalWords;
  qDebug() << "Количество повторений слова \"" << searchWord << "\": " << occurrences;

  // fileData автоматически уничтожится при выходе из области видимости,
  // освобождая память от m_content.
  return 0;
}
