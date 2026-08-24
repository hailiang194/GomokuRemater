#include "SekaiEngine.h"

#include <string>
#include <vector>

namespace
{
    const int BOARD_SIZE = 15;
    const int EMPTY = 0;
    const int BLACK_STONE = 1;
    const int WHITE_STONE = 2;
    const float CELL_SIZE = 40.0f;
    const float STONE_RADIUS = 17.5f;
    const float SIDEBAR_WIDTH = 400.0f;
    const float LAYOUT_GAP = 70.0f;

    struct Point
    {
        int row;
        int col;

        Point()
            : row(0), col(0)
        {
        }

        Point(const int& r, const int& c)
            : row(r), col(c)
        {
        }
    };
}

enum class GameState
{
    MENU,
    PLAYING,
    GAME_OVER
};

class GomokuLayer: public SekaiEngine::Layer::Layer
{
public:
    GomokuLayer()
        : Layer("GomokuLayer"),
          m_state(GameState::MENU),
          m_currentPlayer(BLACK_STONE),
          m_winner(EMPTY),
          m_blinkTimer(0.0f),
          m_cellSize(CELL_SIZE),
          m_boardPx(CELL_SIZE * BOARD_SIZE),
          m_offsetX(0.0f),
          m_offsetY(0.0f),
          m_sidebarX(0.0f)
    {
        _computeLayout();
        _resetGame();
    }

    GomokuLayer(const GomokuLayer& layer)
        : Layer(layer),
          m_state(layer.m_state),
          m_currentPlayer(layer.m_currentPlayer),
          m_winner(layer.m_winner),
          m_winLine(layer.m_winLine),
          m_moves(layer.m_moves),
          m_blinkTimer(layer.m_blinkTimer),
          m_cellSize(layer.m_cellSize),
          m_boardPx(layer.m_boardPx),
          m_offsetX(layer.m_offsetX),
          m_offsetY(layer.m_offsetY),
          m_sidebarX(layer.m_sidebarX)
    {
        for (int row = 0; row < BOARD_SIZE; ++row)
        {
            for (int col = 0; col < BOARD_SIZE; ++col)
            {
                m_board[row][col] = layer.m_board[row][col];
            }
        }
    }

    ~GomokuLayer()
    {
    }

    void OnUpdate(const SekaiEngine::Timestep& elapsed) override
    {
        m_blinkTimer += elapsed.ToSeconds();

        if (m_state == GameState::MENU)
        {
            if (SekaiEngine::Input::IsKeyPressed(SekaiEngine::Input::KEY_SPACE)
                || SekaiEngine::Input::IsButtonPressed(SekaiEngine::Input::BUTTON_LEFT))
            {
                _startNewGame();
            }
            return;
        }

        if (SekaiEngine::Input::IsKeyPressed(SekaiEngine::Input::KEY_ESCAPE))
        {
            m_state = GameState::MENU;
            return;
        }

        if (m_state == GameState::PLAYING)
        {
            if (SekaiEngine::Input::IsKeyPressed(SekaiEngine::Input::KEY_R))
            {
                _startNewGame();
                return;
            }

            if (SekaiEngine::Input::IsKeyPressed(SekaiEngine::Input::KEY_U))
            {
                _undo();
            }

            if (SekaiEngine::Input::IsButtonPressed(SekaiEngine::Input::BUTTON_LEFT))
            {
                int row = 0;
                int col = 0;
                if (_screenToIntersection(SekaiEngine::Input::GetMouseX(), SekaiEngine::Input::GetMouseY(), row, col))
                {
                    _placeStone(row, col);
                }
            }
            return;
        }

        if (SekaiEngine::Input::IsKeyPressed(SekaiEngine::Input::KEY_SPACE)
            || SekaiEngine::Input::IsKeyPressed(SekaiEngine::Input::KEY_R))
//            || SekaiEngine::Input::IsButtonPressed(SekaiEngine::Input::BUTTON_LEFT))
        {
            _startNewGame();
        }
    }

    void OnRender() override
    {
        if (m_state == GameState::MENU)
        {
            _renderMenu();
            return;
        }

        _renderGame();

        if (m_state == GameState::GAME_OVER)
        {
            _renderGameOver();
        }
    }

private:
    GameState m_state;
    int m_board[BOARD_SIZE][BOARD_SIZE];
    int m_currentPlayer;
    int m_winner;
    std::vector<Point> m_winLine;
    std::vector<Point> m_moves;
    float m_blinkTimer;
    float m_cellSize;
    float m_boardPx;
    float m_offsetX;
    float m_offsetY;
    float m_sidebarX;

    void _computeLayout()
    {
        int windowWidth = SekaiEngine::Application::Instance()->Window().GetWidth();
        int windowHeight = SekaiEngine::Application::Instance()->Window().GetHeight();

        float layoutWidth = m_boardPx + LAYOUT_GAP + SIDEBAR_WIDTH;
        m_offsetX = (windowWidth - layoutWidth) / 2.0f;
        if (m_offsetX < 20.0f)
        {
            m_offsetX = 20.0f;
        }

        m_offsetY = (windowHeight - m_boardPx) / 2.0f;
        if (m_offsetY < 20.0f)
        {
            m_offsetY = 20.0f;
        }

        m_sidebarX = m_offsetX + m_boardPx + LAYOUT_GAP;
    }

    void _resetGame()
    {
        for (int row = 0; row < BOARD_SIZE; ++row)
        {
            for (int col = 0; col < BOARD_SIZE; ++col)
            {
                m_board[row][col] = EMPTY;
            }
        }
        m_moves.clear();
        m_winLine.clear();
        m_currentPlayer = BLACK_STONE;
        m_winner = EMPTY;
    }

    void _startNewGame()
    {
        _resetGame();
        m_state = GameState::PLAYING;
    }

    void _undo()
    {
        if (m_moves.empty())
        {
            return;
        }

        Point last = m_moves.back();
        m_moves.pop_back();
        m_board[last.row][last.col] = EMPTY;
        m_currentPlayer = (m_currentPlayer == BLACK_STONE) ? WHITE_STONE : BLACK_STONE;
    }

    void _placeStone(const int& row, const int& col)
    {
        if (m_board[row][col] != EMPTY)
        {
            return;
        }

        m_board[row][col] = m_currentPlayer;
        m_moves.push_back(Point(row, col));

        std::vector<Point> winLine = _checkWinFrom(row, col);
        if (!winLine.empty())
        {
            m_winLine = winLine;
            m_winner = m_currentPlayer;
            m_state = GameState::GAME_OVER;
            return;
        }

        if ((int)m_moves.size() == BOARD_SIZE * BOARD_SIZE)
        {
            m_winner = EMPTY;
            m_state = GameState::GAME_OVER;
            return;
        }

        m_currentPlayer = (m_currentPlayer == BLACK_STONE) ? WHITE_STONE : BLACK_STONE;
    }

    std::vector<Point> _checkWinFrom(const int& row, const int& col)
    {
        const int directions[4][2] = { { 1, 0 }, { 0, 1 }, { 1, 1 }, { 1, -1 } };
        const int player = m_board[row][col];

        for (int d = 0; d < 4; ++d)
        {
            int dr = directions[d][0];
            int dc = directions[d][1];

            int minStep = 0;
            while (true)
            {
                int nextStep = minStep - 1;
                int r = row + dr * nextStep;
                int c = col + dc * nextStep;
                if (r < 0 || r >= BOARD_SIZE || c < 0 || c >= BOARD_SIZE || m_board[r][c] != player)
                {
                    break;
                }
                minStep = nextStep;
            }

            int maxStep = 0;
            while (true)
            {
                int nextStep = maxStep + 1;
                int r = row + dr * nextStep;
                int c = col + dc * nextStep;
                if (r < 0 || r >= BOARD_SIZE || c < 0 || c >= BOARD_SIZE || m_board[r][c] != player)
                {
                    break;
                }
                maxStep = nextStep;
            }

            if (maxStep - minStep + 1 >= 5)
            {
                std::vector<Point> line;
                for (int step = minStep; step <= maxStep; ++step)
                {
                    line.push_back(Point(row + dr * step, col + dc * step));
                }
                return line;
            }
        }

        return std::vector<Point>();
    }

    bool _screenToIntersection(const float& mouseX, const float& mouseY, int& row, int& col)
    {
        float relX = mouseX - m_offsetX;
        float relY = mouseY - m_offsetY;

        if (relX < -m_cellSize / 2.0f || relY < -m_cellSize / 2.0f)
        {
            return false;
        }

        col = (int)(relX / m_cellSize + 0.5f);
        row = (int)(relY / m_cellSize + 0.5f);

        if (row < 0 || row >= BOARD_SIZE || col < 0 || col >= BOARD_SIZE)
        {
            return false;
        }

        return true;
    }

    SekaiEngine::Math::Vector2D _intersectionCenter(const int& row, const int& col)
    {
        return SekaiEngine::Math::Vector2D(
            m_offsetX + col * m_cellSize,
            m_offsetY + row * m_cellSize
        );
    }

    void _drawRect(float x, float y, float width, float height, const SekaiEngine::Render::Color& color)
    {
        SekaiEngine::Shape::Rectangle rect(SekaiEngine::Math::Vector2D(x, y), width, height);

        SekaiEngine::Render::RenderProperties props;
        props.Tint = color;
        SekaiEngine::Render::RectangleRenderParams params(props, rect);
        SekaiEngine::Render::RenderCommand::Render(params);
    }

    void _drawCircle(float x, float y, float radius, const SekaiEngine::Render::Color& color)
    {
        SekaiEngine::Shape::Circle circle(SekaiEngine::Math::Vector2D(x, y), radius);
        SekaiEngine::Render::API::DrawCircle(circle, color);
    }

    void _drawCenteredText(const char* text, const float& centerY, const float& fontSize,
        const SekaiEngine::Render::Color& color)
    {
        int windowWidth = SekaiEngine::Application::Instance()->Window().GetWidth();
        float textWidth = (float)std::string(text).length() * (fontSize * 0.5f + 1.0f);
        SekaiEngine::Render::API::DrawText(
            text,
            SekaiEngine::Math::Vector2D(windowWidth / 2.0f - textWidth / 2.0f, centerY),
            color,
            fontSize
        );
    }

    void _renderMenu()
    {
        int windowWidth = SekaiEngine::Application::Instance()->Window().GetWidth();
        int windowHeight = SekaiEngine::Application::Instance()->Window().GetHeight();

        _drawRect(0.0f, 0.0f, (float)windowWidth, (float)windowHeight, (SekaiEngine::Render::Color)0x232830ff);

        _drawCircle(windowWidth / 2.0f - 130.0f, windowHeight / 2.0f - 90.0f, 24.0f,
            (SekaiEngine::Render::Color)0x18181bff);
        _drawCircle(windowWidth / 2.0f + 130.0f, windowHeight / 2.0f - 90.0f, 24.0f,
            (SekaiEngine::Render::Color)0xfafafaff);

        _drawCenteredText("GOMOKU", windowHeight / 2.0f - 120.0f, 80.0f, (SekaiEngine::Render::Color)0xf0e6d2ff);
        _drawCenteredText("Five in a Row", windowHeight / 2.0f - 30.0f, 30.0f,
            (SekaiEngine::Render::Color)0xc9a45cff);

        if (((int)(m_blinkTimer * 1.6f)) % 2 == 0)
        {
            _drawCenteredText("Press SPACE or Click to Start", windowHeight / 2.0f + 60.0f, 32.0f,
                (SekaiEngine::Render::Color)0xffffffff);
        }

        _drawCenteredText("Black moves first - align five stones to win", windowHeight / 2.0f + 140.0f, 22.0f,
            (SekaiEngine::Render::Color)0xa8b0bcff);
        _drawCenteredText("Click: place stone   U: undo   R: restart   Esc: menu", windowHeight / 2.0f + 180.0f, 22.0f,
            (SekaiEngine::Render::Color)0xa8b0bcff);
    }

    void _renderGame()
    {
        int windowWidth = SekaiEngine::Application::Instance()->Window().GetWidth();
        int windowHeight = SekaiEngine::Application::Instance()->Window().GetHeight();

        _drawRect(0.0f, 0.0f, (float)windowWidth, (float)windowHeight, (SekaiEngine::Render::Color)0x232830ff);
        _drawBoard();
        _drawHoverGhost();
        _drawStones();
        _drawSidebar();
    }

    void _drawBoard()
    {
        _drawRect(m_offsetX, m_offsetY, m_boardPx, m_boardPx, (SekaiEngine::Render::Color)0xdcb35cff);

        for (int i = 0; i < BOARD_SIZE; ++i)
        {
            float colX = m_offsetX + i * m_cellSize;
            _drawRect(colX - 1.0f, m_offsetY, 2.0f, m_boardPx, (SekaiEngine::Render::Color)0x3a2a18cc);

            float rowY = m_offsetY + i * m_cellSize;
            _drawRect(m_offsetX, rowY - 1.0f, m_boardPx, 2.0f, (SekaiEngine::Render::Color)0x3a2a18cc);
        }

        const int stars[5][2] = { { 3, 3 }, { 3, 11 }, { 7, 7 }, { 11, 3 }, { 11, 11 } };
        for (int s = 0; s < 5; ++s)
        {
            SekaiEngine::Math::Vector2D center = _intersectionCenter(stars[s][0], stars[s][1]);
            _drawCircle(center.X(), center.Y(), 4.5f, (SekaiEngine::Render::Color)0x3a2a18cc);
        }
    }

    void _drawStones()
    {
        for (int i = 0; i < (int)m_winLine.size(); ++i)
        {
            SekaiEngine::Math::Vector2D center = _intersectionCenter(m_winLine[i].row, m_winLine[i].col);
            _drawCircle(center.X(), center.Y(), STONE_RADIUS + 4.0f, (SekaiEngine::Render::Color)0xffd700ff);
        }

        for (int row = 0; row < BOARD_SIZE; ++row)
        {
            for (int col = 0; col < BOARD_SIZE; ++col)
            {
                if (m_board[row][col] == EMPTY)
                {
                    continue;
                }

                SekaiEngine::Math::Vector2D center = _intersectionCenter(row, col);
                bool isBlack = m_board[row][col] == BLACK_STONE;
                _drawCircle(center.X(), center.Y(), STONE_RADIUS + 1.5f,
                    isBlack ? (SekaiEngine::Render::Color)0x000000ff : (SekaiEngine::Render::Color)0x555555ff);
                _drawCircle(center.X(), center.Y(), STONE_RADIUS,
                    isBlack ? (SekaiEngine::Render::Color)0x18181bff : (SekaiEngine::Render::Color)0xfafafaff);
            }
        }

        if (!m_moves.empty())
        {
            Point last = m_moves.back();
            SekaiEngine::Math::Vector2D center = _intersectionCenter(last.row, last.col);
            bool isBlack = m_board[last.row][last.col] == BLACK_STONE;
            _drawCircle(center.X(), center.Y(), 4.0f,
                isBlack ? (SekaiEngine::Render::Color)0xfafafaff : (SekaiEngine::Render::Color)0xff3b30ff);
        }
    }

    void _drawHoverGhost()
    {
        if (m_state != GameState::PLAYING)
        {
            return;
        }

        float mouseX = SekaiEngine::Input::GetMouseX();
        float mouseY = SekaiEngine::Input::GetMouseY();

        int row = 0;
        int col = 0;
        if (!_screenToIntersection(mouseX, mouseY, row, col) || m_board[row][col] != EMPTY)
        {
            return;
        }

        SekaiEngine::Math::Vector2D center = _intersectionCenter(row, col);
        SekaiEngine::Render::Color ghost = (m_currentPlayer == BLACK_STONE)
            ? (SekaiEngine::Render::Color)0x18181b66
            : (SekaiEngine::Render::Color)0xfafafa66;
        _drawCircle(center.X(), center.Y(), STONE_RADIUS, ghost);
    }

    void _drawSidebar()
    {
        float x = m_sidebarX;
        float y = m_offsetY;

        SekaiEngine::Render::API::DrawText(
            "GOMOKU",
            SekaiEngine::Math::Vector2D(x, y),
            (SekaiEngine::Render::Color)0xf0e6d2ff,
            48.0f
        );

        y += 90.0f;
        _drawRect(x, y, SIDEBAR_WIDTH, 2.0f, (SekaiEngine::Render::Color)0x4a505cff);

        y += 40.0f;
        SekaiEngine::Render::Color stoneColor = (m_currentPlayer == BLACK_STONE)
            ? (SekaiEngine::Render::Color)0x18181bff
            : (SekaiEngine::Render::Color)0xfafafaff;
        _drawCircle(x + 16.0f, y + 14.0f, 15.0f, stoneColor);

        std::string turnText = (m_currentPlayer == BLACK_STONE) ? "Black's turn" : "White's turn";
        if (m_state == GameState::GAME_OVER)
        {
            turnText = (m_winner == BLACK_STONE) ? "Black won" : (m_winner == WHITE_STONE) ? "White won" : "Draw";
        }
        SekaiEngine::Render::API::DrawText(
            turnText.c_str(),
            SekaiEngine::Math::Vector2D(x + 50.0f, y),
            (SekaiEngine::Render::Color)0xffffffff,
            28.0f
        );

        y += 60.0f;
        std::string movesText = "Moves: " + std::to_string(m_moves.size());
        SekaiEngine::Render::API::DrawText(
            movesText.c_str(),
            SekaiEngine::Math::Vector2D(x, y),
            (SekaiEngine::Render::Color)0xa8b0bcff,
            24.0f
        );

        y += 80.0f;
        _drawRect(x, y, SIDEBAR_WIDTH, 2.0f, (SekaiEngine::Render::Color)0x4a505cff);

        y += 30.0f;
        const char* controls[] = {
            "Click - place stone",
            "U - undo move",
            "R - restart game",
            "Esc - back to menu"
        };
        for (int i = 0; i < 4; ++i)
        {
            SekaiEngine::Render::API::DrawText(
                controls[i],
                SekaiEngine::Math::Vector2D(x, y + i * 36.0f),
                (SekaiEngine::Render::Color)0xa8b0bcff,
                22.0f
            );
        }
    }

    void _renderGameOver()
    {
        int windowWidth = SekaiEngine::Application::Instance()->Window().GetWidth();
        int windowHeight = SekaiEngine::Application::Instance()->Window().GetHeight();

        _drawRect(0.0f, 0.0f, (float)windowWidth, (float)windowHeight, (SekaiEngine::Render::Color)0x000000a0);

        std::string resultText;
        SekaiEngine::Render::Color resultColor = (SekaiEngine::Render::Color)0xffd700ff;
        if (m_winner == BLACK_STONE)
        {
            resultText = "BLACK WINS!";
        }
        else if (m_winner == WHITE_STONE)
        {
            resultText = "WHITE WINS!";
        }
        else
        {
            resultText = "DRAW!";
            resultColor = (SekaiEngine::Render::Color)0xffffffff;
        }

        _drawCenteredText(resultText.c_str(), windowHeight / 2.0f - 80.0f, 64.0f, resultColor);

        if (((int)(m_blinkTimer * 1.6f)) % 2 == 0)
        {
            _drawCenteredText("Press SPACE to Play Again", windowHeight / 2.0f + 20.0f, 30.0f,
                (SekaiEngine::Render::Color)0xffffffff);
        }

        _drawCenteredText("Press ESC for Menu", windowHeight / 2.0f + 80.0f, 24.0f,
            (SekaiEngine::Render::Color)0xa8b0bcff);
    }
};

class GomokuApplication: public SekaiEngine::Application
{
public:
    GomokuApplication()
        : Application()
    {
        PushLayer(new GomokuLayer());
    }

    GomokuApplication(const GomokuApplication& app)
        : Application(app)
    {
    }

    ~GomokuApplication()
    {
    }
};

SekaiEngine::Application* SekaiEngine::CreateApplication()
{
    return new GomokuApplication();
}
