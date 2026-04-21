#ifndef GAME_H
#define GAME_H

#include <string>

struct Node;
struct GameState;
class Card;
class Pile;

/**
 * Skill card type
 * MULTIPLIER: Increases the score multiplier for the next score card
 * HEAD_BUTT: Moves the card at the bottom (tail) of the discard pile to the top (head) of the draw pile
 */
enum SkillCardType {
    MULTIPLIER,
    HEAD_BUTT,
};

/** 
 * Card base class
 * TODO: Add member variables and functions if needed
 */
class Card {
public:
    explicit Card() = default;
    virtual ~Card() = default;
    // Execute card effect, implemented by derived classes. You need to implement the specific effect of the current card type in each derived class
    virtual void play(GameState& game_state) = 0;
};

/** 
 * Score card class
 * TODO: Add member variables and functions as needed
 * You can modify the destructor if needed
 */
class ScoreCard: public Card {
private:
    int point_{};
public:
    explicit ScoreCard(int point);
    void play(GameState &game_state) override;
    ~ScoreCard() override = default;
};

/** 
 * Skill card class
 * TODO: Add member variables and functions as needed
 * You can modify the destructor if needed
 */
class SkillCard: public Card {
private:
    SkillCardType type_{};
public:
    explicit SkillCard(SkillCardType skill_card_type);
    void play(GameState &game_state) override;
    ~SkillCard() override = default;
};

/**
 * Power card class
 * TODO: Add member variables and functions as needed
 * You can modify the destructor if needed
 */
class PowerCard: public Card {
private:
    int plus_count_{};
public:
    explicit PowerCard(int plus_count);
    void play(GameState &game_state) override;
    ~PowerCard() override = default;
};

/** 
 * Linked list node structure
 * TODO: Add or modify member variables and functions as needed
 */
struct Node {
    Card* card{nullptr};
    Node* next{nullptr};
    Node(Card* c=nullptr): card(c), next(nullptr) {}
};

/** 
 * Pile class
 * All three piles (draw pile, discard pile, hand pile) are represented using this class
 * TODO: Modify as needed, add member variables and functions
 */
class Pile {
private:
    int size_;
    Node* head_{nullptr};
    Node* tail_{nullptr};

public:
    friend void outShuffle(GameState&);
    friend void inShuffle(GameState&);
    friend void oddEvenShuffle(GameState&);
    friend class GameController;

    // Constructor and destructor declarations
    // Please implement them in the later part of the file
    Pile();
    ~Pile();

    // Return pile size
    int size() const {
        return size_;
    }

    // Check if pile is empty
    bool empty() const {
        return size_ == 0;
    }

    // Add a card to the end of the pile
    // This function is used to initialize the pile in main.cpp
    // Please implement this function in the later part of the file
    void appendCard(Card* card);
    // remove from head, return card pointer (and delete node)
    Card* popHead();
    // remove from tail, return card pointer
    Card* popTail();
    // push a card pointer to head
    void pushHeadCard(Card* card);
    // append existing card pointer
    void appendExisting(Card* card) { appendCard(card); }
    // move all nodes from another pile preserving order to this tail
    void moveAllFrom(Pile& other);
    // move all nodes from another pile in reverse order
    void moveAllFromReversed(Pile& other);
    // split by odd/even positions from other (1-based), move odds first then evens
    void moveOddEvenFrom(Pile& other);
};

/**
 * Game state structure
 * Stores current game state information such as discard pile, draw pile, hand pile status, total score, current multiplier, etc.
 * TODO: Add member variables and functions as needed
 */
struct GameState {
    Pile hand_{};            // Hand pile
    Pile draw_pile_{};       // Draw pile
    Pile discard_pile_{};    // Discard pile
    long long total_score{0};
    long long plus_count{0};
    int multiplier{1};
};

/** 
 * Shuffle function declarations
 * outShuffle: Shuffle the discard pile into the draw pile in order
 * inShuffle: Shuffle the discard pile into the draw pile in reverse order
 * oddEvenShuffle: Separate the discard pile by odd and even positions, with odd positions first and even positions last
 * Please implement these functions in the later part of this file
*/
void outShuffle(GameState &game_state);
void inShuffle(GameState &game_state);
void oddEvenShuffle(GameState &game_state);

/**
 * Game controller class
 * Used to handle game logic
 */
class GameController {
private:
    GameState game_state_;
    // Shuffle function pointer
    void (*shuffle_)(GameState&);
    // helper to put a card into discard tail
    void discard(Card* c) { game_state_.discard_pile_.appendCard(c); }
public:
    explicit GameController(int mode);

    // Draw 5 cards from the draw pile to the hand pile
    // This is a function declaration, please implement this function in the later part of the file
    void draw();

    // Play the card_to_play-th card in the hand pile (counting from 1)
    // This is a function declaration, please implement this function in the later part of the file
    void play(int card_to_play);

    // End the current turn, move all cards in the hand pile to the discard pile
    // This is a function declaration, please implement this function in the later part of the file
    void finish();

    // Shuffle in the specified manner
    // This is a function declaration, please implement this function in the later part of the file
    void shuffle();

    // Query current total score
    // This is a function declaration, please implement this function in the later part of the file
    int queryScore();

    // Query draw pile size
    int queryDrawPileSize() const {
        return game_state_.draw_pile_.size();
    }

    // Query hand pile size
    int queryHandSize() const {
        return game_state_.hand_.size();
    }

    // Query discard pile size
    int queryDiscardPileSize() const {
        return game_state_.discard_pile_.size();
    }

    // Get reference to the draw pile
    // Used to load cards in main.cpp
    Pile& drawPile() {
        return game_state_.draw_pile_;
    }
};

// ================= 洗牌函数实现 ===================

/**
 * Shuffle the discard pile into the draw pile in order
 * TODO: Implement this function
 */
void outShuffle(GameState& game_state) {
    // append discard pile to draw pile preserving order
    game_state.draw_pile_.moveAllFrom(game_state.discard_pile_);
}

/**
 * Shuffle the discard pile into the draw pile in reverse order
 * TODO: Implement this function
 */
void inShuffle(GameState& game_state) {
    // append discard pile to draw pile reversed
    game_state.draw_pile_.moveAllFromReversed(game_state.discard_pile_);
}

/**
 * Separate the discard pile by odd and even positions, with odd positions first and even positions last, and shuffle into the draw pile
 * TODO: Implement this function
 */
void oddEvenShuffle(GameState& game_state) {
    game_state.draw_pile_.moveOddEvenFrom(game_state.discard_pile_);
}
    
// ======================================================




// ================== Game State Structure Implementation ===================
// If you added functions to the GameState structure, you can implement them here





// ======================================================




// ================= Card Class Implementation ===========================

// === Score Card Class Implementation ===
class ScoreCard;
class SkillCard;
class PowerCard;

// We will store needed fields in derived classes

// === Score Card Class Implementation ===
ScoreCard::ScoreCard(int point) : point_(point) {}

void ScoreCard::play(GameState &game_state) {
   long long gain = (long long)(point_ + game_state.plus_count) * (long long)game_state.multiplier;
   game_state.total_score += gain;
   game_state.multiplier = 1;
}
// ===================

// === Skill Card Class Implementation ===
SkillCard::SkillCard(SkillCardType skill_card_type) : type_(skill_card_type) {}
void SkillCard::play(GameState &game_state) {
    if (type_ == SkillCardType::MULTIPLIER) {
        game_state.multiplier += 1;
    } else if (type_ == SkillCardType::HEAD_BUTT) {
        // move discard tail to draw head if exists
        Card* c = game_state.discard_pile_.popTail();
        if (c) {
            game_state.draw_pile_.pushHeadCard(c);
        }
    }
}
// ===================

// === Power Card Class Implementation ===

// === Power Card Class Implementation ===
PowerCard::PowerCard(int plus_count) : plus_count_(plus_count) {}
void PowerCard::play(GameState &game_state) {
    game_state.plus_count += plus_count_;
}
// ===================

// ======================================================




// ================= Pile Class Implementation ===========================
Pile::Pile() : size_(0), head_(nullptr), tail_(nullptr) {}
Pile::~Pile() {
    Node* cur = head_;
    while (cur) {
        Node* nxt = cur->next;
        delete cur->card;
        delete cur;
        cur = nxt;
    }
    head_ = tail_ = nullptr;
    size_ = 0;
}

/**
  * Add a card to the end of the pile
  * TODO: Implement this function
  */
void Pile::appendCard(Card* card) {
    if (!card) return;
    Node* node = new Node(card);
    if (!head_) {
        head_ = tail_ = node;
    } else {
        tail_->next = node;
        tail_ = node;
    }
    ++size_;
}

Card* Pile::popHead() {
    if (!head_) return nullptr;
    Node* node = head_;
    head_ = head_->next;
    if (!head_) tail_ = nullptr;
    Card* c = node->card;
    delete node;
    --size_;
    return c;
}

Card* Pile::popTail() {
    if (!tail_) return nullptr;
    if (head_ == tail_) {
        Card* c = tail_->card;
        delete tail_;
        head_ = tail_ = nullptr;
        --size_;
        return c;
    }
    Node* prev = head_;
    while (prev->next != tail_) prev = prev->next;
    Card* c = tail_->card;
    delete tail_;
    tail_ = prev;
    tail_->next = nullptr;
    --size_;
    return c;
}

void Pile::pushHeadCard(Card* card) {
    if (!card) return;
    Node* node = new Node(card);
    if (!head_) {
        head_ = tail_ = node;
    } else {
        node->next = head_;
        head_ = node;
    }
    ++size_;
}

void Pile::moveAllFrom(Pile& other) {
    // append other's list preserving order
    if (other.size_ == 0) return;
    if (!head_) {
        head_ = other.head_;
        tail_ = other.tail_;
    } else {
        tail_->next = other.head_;
        tail_ = other.tail_;
    }
    size_ += other.size_;
    other.head_ = other.tail_ = nullptr;
    other.size_ = 0;
}

void Pile::moveAllFromReversed(Pile& other) {
    // reverse other's linked list and append
    if (other.size_ == 0) return;
    Node* prev = nullptr;
    Node* cur = other.head_;
    while (cur) {
        Node* nxt = cur->next;
        cur->next = prev;
        prev = cur;
        cur = nxt;
    }
    // now prev is new head (reversed), other.head_/tail_ swapped roles
    other.head_ = nullptr;
    other.tail_ = nullptr;
    // append reversed list (prev..end)
    if (!head_) {
        head_ = prev;
        // find tail
        Node* t = prev;
        while (t && t->next) t = t->next;
        tail_ = t;
    } else {
        tail_->next = prev;
        // move to end
        while (tail_->next) tail_ = tail_->next;
    }
    size_ += other.size_;
    other.size_ = 0;
}

void Pile::moveOddEvenFrom(Pile& other) {
    if (other.size_ == 0) return;
    // Build two lists: odd and even positions from other's head (1-based)
    Node* odd_head = nullptr; Node* odd_tail = nullptr;
    Node* even_head = nullptr; Node* even_tail = nullptr;
    int idx = 1;
    Node* cur = other.head_;
    while (cur) {
        Node* nxt = cur->next;
        cur->next = nullptr;
        if (idx % 2 == 1) {
            if (!odd_head) odd_head = odd_tail = cur; else { odd_tail->next = cur; odd_tail = cur; }
        } else {
            if (!even_head) even_head = even_tail = cur; else { even_tail->next = cur; even_tail = cur; }
        }
        ++idx;
        cur = nxt;
    }
    // Concatenate odd then even
    Node* new_head = odd_head;
    Node* new_tail = odd_tail ? odd_tail : nullptr;
    if (odd_tail) odd_tail->next = even_head; else new_head = even_head;
    if (even_tail) new_tail = even_tail; else if (!new_tail) new_tail = odd_tail;

    // Append to this pile
    if (!head_) {
        head_ = new_head;
        tail_ = new_tail;
    } else {
        tail_->next = new_head;
        if (new_tail) tail_ = new_tail; else {
            // if moved nothing, keep tail
        }
    }
    size_ += other.size_;
    other.head_ = other.tail_ = nullptr;
    other.size_ = 0;
}

// TODO: Implement the functions you declared

// ======================================================




// ================= Game Controller Class Implementation ======================

/**
 * Constructor, initialize game state and shuffle mode
 * @param mode Shuffle mode, 1 for outShuffle, 2 for inShuffle, 3 for oddEvenShuffle
 * TODO: Implement this function
 */
GameController::GameController(int mode){
    // set shuffle mode
    if (mode == 1) shuffle_ = &outShuffle;
    else if (mode == 2) shuffle_ = &inShuffle;
    else shuffle_ = &oddEvenShuffle;
}
/**
 * Draw 5 cards from the draw pile to the hand pile
 * TODO: Implement this function
 */
void GameController::draw() {
    // draw up to 5 cards; if draw pile empty during drawing and discard not empty, shuffle
    int to_draw = 5;
    for (int i = 0; i < to_draw; ++i) {
        if (game_state_.draw_pile_.empty()) {
            if (!game_state_.discard_pile_.empty()) {
                shuffle();
            } else {
                // nothing to draw
            }
        }
        if (game_state_.draw_pile_.empty()) break;
        Card* c = game_state_.draw_pile_.popHead();
        game_state_.hand_.appendCard(c);
    }
}

/**
 * Play the card_to_play-th card in the hand pile (counting from 1)
 * TODO: Implement this function
 * Reference implementation approach:
    * 1. Find the corresponding hand card node
    * 2. Remove the card from the hand pile
    * 3. Execute the card's effect
    * 4. If it's a score card or skill card, move it to the discard pile; if it's a power card, delete it
 */
void GameController::play(int card_to_play) {
    if (card_to_play <= 0 || game_state_.hand_.empty()) return;
    // traverse linked list to find index (1-based)
    Node* prev = nullptr;
    Node* cur = game_state_.hand_.head_;
    int idx = 1;
    while (cur && idx < card_to_play) { prev = cur; cur = cur->next; ++idx; }
    if (!cur) return; // out of range
    // detach node
    if (prev) prev->next = cur->next; else game_state_.hand_.head_ = cur->next;
    if (cur == game_state_.hand_.tail_) game_state_.hand_.tail_ = prev;
    game_state_.hand_.size_--;
    Card* card = cur->card;
    delete cur;
    // Execute effect based on dynamic type using downcasts via virtual + RTTI unsafe; but no RTTI fields. We'll use dynamic_cast by declaring virtual destructor only. It's fine.
    // To decide discard vs destroy: POWER is destroyed, others discarded. We'll infer by dynamic_cast.
    // Implement card effects via virtual play
    card->play(game_state_);

    // Determine type via dynamic_cast
    if (dynamic_cast<PowerCard*>(card) != nullptr) {
        // destroyed after effect
        delete card;
    } else {
        // SCORE or SKILL -> discard pile tail
        game_state_.discard_pile_.appendCard(card);
    }
}

/**
 * Shuffle in the specified manner
 * TODO: Implement this function
 */
void GameController::shuffle() {
    if (shuffle_) shuffle_(game_state_);
}

/**
 * End the current turn, move all cards in the hand pile to the discard pile
 * TODO: Implement this function
 */
void GameController::finish() {
    // move all hand cards to discard pile tail in order
    game_state_.discard_pile_.moveAllFrom(game_state_.hand_);
}

/**
 * Query current total score
 * TODO: Implement this function
 */
int GameController::queryScore() {
    return (int)game_state_.total_score;
}

#endif //GAME_H
