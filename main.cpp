#include <iostream>
#include <SFML/Graphics.hpp>
#include <vector>
#include <random>
void drawGallows(sf::RenderWindow &window,
                 const sf::RectangleShape &base,
                 const sf::RectangleShape &pole,
                 const sf::RectangleShape &beam,
                 const sf::RectangleShape &rope
                ){
    
    window.draw(base);
    window.draw(pole);
    window.draw(beam);
    window.draw(rope);
}

void drawPerson(sf::RenderWindow &window,
                const sf::CircleShape &head,
                const sf::RectangleShape &neck,
                const sf::RectangleShape &torso,
                const sf::RectangleShape &leftArm,
                const sf::RectangleShape &rightArm,
                const sf::RectangleShape &leftLeg,
                const sf::RectangleShape &rightLeg,
                bool &headCondition,
                bool &neckCondition,
                bool &torsoCondition,
                bool &rightArmCondition,
                bool &leftArmCondition,
                bool &rightLegCondition,
                bool &leftLegCondition){

    if (headCondition == true){
        window.draw(head);
    }
    if (neckCondition == true){
        window.draw(neck);
    }
    if (torsoCondition == true){
        window.draw(torso);
    }
    if (rightArmCondition == true){
        window.draw(rightArm);
    }
    if (leftArmCondition == true){
        window.draw(leftArm);
    }
    if (rightLegCondition == true){
        window.draw(rightLeg);
    }
    if (leftLegCondition == true){
        window.draw(leftLeg);
    }


}
void checkGuess(
    std::string &secretWord,
    int &correctGuesses,
    std::string &guessedWord,
    int &wordLength,
    int &incorrectGuesses,
    char alphabet[],
    char letterGuess
){
    
    bool foundMatch = false;
    bool inAlphabet = false;

    for (int i = 0; i < 26; i++){
        if (alphabet[i] == letterGuess){
            alphabet[i] = 'X';
            inAlphabet = true;
            break;
            }
        }
    if (inAlphabet == false){
        std::cout << "Invalid guess" << '\n';
        return;
    }
    for (int i = 0; i < wordLength; i++){
        if (letterGuess == secretWord[i]){
            secretWord[i] = 'X';
            guessedWord[i] = letterGuess;
            correctGuesses += 1;
            foundMatch = true;
        }
    }
    if (foundMatch == false){
        incorrectGuesses += 1;

    }
}
std::string checkStatus(
    int correctGuesses,
    int incorrectGuesses,
    int wordLength,
    int bodyParts
){
    if (correctGuesses == wordLength){
        return "won";
    } else if (incorrectGuesses >= bodyParts){
        return "lost";
    } else {
        return "neutral";
    }
}

void restartGame(
    int &correctGuesses,
    int &incorrectGuesses,
    bool &gameOver,
    std::string &status,
    bool &headCondition,
    bool &neckCondition,
    bool &torsoCondition,
    bool &rightArmCondition,
    bool &leftArmCondition,
    bool &rightLegCondition,
    bool &leftLegCondition,
    char alphabet[],
    int arraySize,
    std::string &guessedWord,
    std::string &secretWord,
    std::string &word,
    std::vector<std::string> &words,
    std::mt19937 &generator,
    std::uniform_int_distribution<int> &distribution,
    int &wordLength
){ 
    correctGuesses = 0;
    incorrectGuesses = 0;
    gameOver = false;
    status = "neutral";
    headCondition = false;
    neckCondition = false;
    torsoCondition = false;
    rightArmCondition = false;
    leftArmCondition = false;
    rightLegCondition = false;
    leftLegCondition = false;
    
    int randomIndex = distribution(generator);

    word = words[randomIndex];

    secretWord = word;

    wordLength = word.length();

    guessedWord = std::string(word.length(), '_');

    for (int i = 0; i < arraySize; i++){
        alphabet[i] = 'a' + i;
    }
}
int main(){
    char alphabet[26] = {'a','b','c','d','e','f','g','h','i','j','k','l','m','n','o','p','q','r','s','t','u','v','w','x','y','z'};
    int bodyParts = 7;
    int correctGuesses = 0;
    int incorrectGuesses = 0;
    bool gameOver = false;
    std::string status = "neutral";
    int arraySize = 26;

    std::vector<std::string> words = {
        "apple",
        "house",
        "computer",
        "ocean",
        "planet",
        "guitar"
    };

    std::random_device rd;
    std::mt19937 generator(rd());

    std::uniform_int_distribution<int> distribution(0, words.size() - 1);

    int randomIndex = distribution(generator);
    std::string secretWord = words[randomIndex];
    std::string word = secretWord;
    int wordLength = secretWord.length();
    std::string guessedWord(wordLength, '_');
    
    sf::RectangleShape base(sf::Vector2f(200.f,20.f));
    base.setPosition(sf::Vector2f(10.f,580.f));

    sf::RectangleShape pole(sf::Vector2f(30.f,480.f));
    pole.setPosition(sf::Vector2f(95.f,100.f));

    sf::RectangleShape beam(sf::Vector2f(200.f,10.f));
    beam.setPosition(sf::Vector2f(95.f,90.f));

    sf::RectangleShape rope(sf::Vector2f(10.f,40.f));
    rope.setPosition(sf::Vector2f(260.f,100.f));
    rope.setFillColor(sf::Color::Yellow);



    sf::CircleShape head(25.f);
    head.setPosition(sf::Vector2f(240.f, 140.f));
    bool headCondition = false;

    sf::RectangleShape neck(sf::Vector2f(16.f,30.f));
    neck.setPosition(sf::Vector2f(257.f,190.f));
    bool neckCondition = false;

    sf::RectangleShape torso(sf::Vector2f(16.f,140.f));
    torso.setPosition(sf::Vector2f(257.f,220.f));
    bool torsoCondition = false;

    sf::RectangleShape rightArm(sf::Vector2f(10.f,100.f));
    rightArm.setPosition(sf::Vector2f(257.f,220.f));
    rightArm.setRotation(sf::degrees(45.f));
    bool rightArmCondition = false;


    sf::RectangleShape leftArm(sf::Vector2f(10.f,100.f));
    leftArm.setOrigin(sf::Vector2f(10.f,0.f));
    leftArm.setPosition(sf::Vector2f(273.f,220.f));
    leftArm.setRotation(sf::degrees(315.f));
    bool leftArmCondition = false;

    sf::RectangleShape rightLeg(sf::Vector2f(10.f,150.f));
    rightLeg.setPosition(sf::Vector2f(257.f,350.f));
    rightLeg.setRotation(sf::degrees(45.f));
    bool rightLegCondition = false;

    sf::RectangleShape leftLeg(sf::Vector2f(10.f,150.f));
    leftLeg.setOrigin(sf::Vector2f(10.f,0.f));
    leftLeg.setPosition(sf::Vector2f(273.f,350.f));
    leftLeg.setRotation(sf::degrees(315.f));
    bool leftLegCondition = false;



    sf::Font font;

    if (!font.openFromFile("Roboto-Regular.ttf")){
        std::cerr << "Failed to load font\n";
        return 1;
    }


    sf::Text wordText(font);
    wordText.setCharacterSize(50);
    wordText.setFillColor(sf::Color::White);
    wordText.setPosition({350.f, 500.f});

    sf::Text incorrectText(font);
    incorrectText.setCharacterSize(25);
    incorrectText.setFillColor(sf::Color::White);
    incorrectText.setPosition({500.f, 100.f});

    sf::Text alphabetText(font);
    alphabetText.setCharacterSize(20);
    alphabetText.setFillColor(sf::Color::White);
    alphabetText.setPosition({400.f, 150.f});

    sf::Text statusText(font);
    statusText.setCharacterSize(30);
    statusText.setFillColor(sf::Color::White);
    statusText.setPosition({410.f, 200.f});


    //1.Enter guess, 2. Check if guess is in the secret word, 3. If guess is in the secret word then fill in its spot in the guessed word, otherwise draw a body part.
    sf::RenderWindow window(sf::VideoMode({800,600}), "SFML Hangman");

    while (window.isOpen()) {
        while (const std::optional event = window.pollEvent()) {
            if (event->is<sf::Event::Closed>()) {
                window.close();
            }

            if (const auto* textEntered =
                    event->getIf<sf::Event::TextEntered>()) {

                char32_t typedCharacter =
                    textEntered->unicode;

                if (gameOver == false && typedCharacter >= 'a' &&
                    typedCharacter <= 'z') {

                    char letterGuess =
                        static_cast<char>(typedCharacter);

                    checkGuess(
                        secretWord,
                        correctGuesses,
                        guessedWord,
                        wordLength,
                        incorrectGuesses,
                        alphabet,
                        letterGuess
                    );

                    std::cout << guessedWord << '\n';
                    std::cout << "Incorrect guesses: "
                            << incorrectGuesses << '\n';

                    status = checkStatus(
                        correctGuesses,
                        incorrectGuesses,
                        wordLength,
                        bodyParts
                    );

                    if (status == "won") {
                        std::cout << "You Won\n";
                        gameOver = true;
                    } else if (status == "lost") {
                        std::cout << "You Lost\n";
                        std::cout << "The word was: "
                        << word << '\n';
                        gameOver = true;
                        
                    }
                } else if (typedCharacter == 'r'){
                    std::cout << "restart requested";
                    restartGame(correctGuesses, incorrectGuesses, gameOver, status, headCondition, neckCondition, torsoCondition, rightArmCondition, leftArmCondition, rightLegCondition,
                         leftLegCondition, alphabet, arraySize, guessedWord, secretWord, word, words, generator, distribution, wordLength);
                }
            }
        }
        switch (incorrectGuesses) {
            case 1:
                headCondition = true;
                break;
            case 2:
                neckCondition = true;
                break;
            case 3:
                torsoCondition = true;
                break;
            case 4:
                rightArmCondition = true;
                break;
            case 5:
                leftArmCondition = true;
                break;
            case 6:
                rightLegCondition = true;
                break;
            case 7:
                leftLegCondition = true;
                break;
        }


        window.clear(sf::Color::Black);
        drawGallows(window, base, pole, beam, rope);
        drawPerson(window, head, neck, torso, leftArm, rightArm, leftLeg, rightLeg,
                   headCondition, neckCondition, torsoCondition, rightArmCondition,
                   leftArmCondition, rightLegCondition, leftLegCondition);
        wordText.setString(guessedWord);
        window.draw(wordText);
        std::string incorrectDisplay =
        "Incorrect guesses: " +
        std::to_string(incorrectGuesses) +
        " / " + 
        std::to_string(bodyParts);
        incorrectText.setString(incorrectDisplay);
        window.draw(incorrectText);
        std::string alphabetDisplay = "";
        for (int i = 0; i < 26; i++){
            if (alphabet[i] == 'X'){
                alphabetDisplay += '_';
                alphabetDisplay += ' ';
            } else {
                alphabetDisplay += alphabet[i];
                alphabetDisplay += ' ';
            }
        }
        alphabetText.setString(alphabetDisplay);
        window.draw(alphabetText);
        if (status == "won"){
            statusText.setString("You Won (press \"r\" to restart)");
        } else if (status == "lost"){
            statusText.setString("You Lost. The word was:\n" + word + "\n" + "(press \"r\" to restart)");
        } else {
            statusText.setString("");
        }
        window.draw(statusText);
        window.display();
    }
return 0;
}
