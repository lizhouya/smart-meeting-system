const canvas = document.getElementById('gameCanvas');
const ctx = canvas.getContext('2d');
const scoreElement = document.getElementById('score');

const gridSize = 20;
const tileCount = canvas.width / gridSize;

let score = 0;
let snake = [
    { x: 10, y: 10 }, // Head
];
let food = { x: 15, y: 15 };
let dx = 0;
let dy = 0;
let gameInterval;
let isGameStarted = false;

// 监听键盘事件
document.addEventListener('keydown', keyDownEvent);

function keyDownEvent(e) {
    // 防止按键导致页面滚动
    if([32, 37, 38, 39, 40].indexOf(e.keyCode) > -1) {
        e.preventDefault();
    }

    if (!isGameStarted) {
        startGame();
        isGameStarted = true;
    }

    // 左箭头 或 A
    if ((e.keyCode === 37 || e.keyCode === 65) && dx !== 1) {
        dx = -1;
        dy = 0;
    }
    // 上箭头 或 W
    else if ((e.keyCode === 38 || e.keyCode === 87) && dy !== 1) {
        dx = 0;
        dy = -1;
    }
    // 右箭头 或 D
    else if ((e.keyCode === 39 || e.keyCode === 68) && dx !== -1) {
        dx = 1;
        dy = 0;
    }
    // 下箭头 或 S
    else if ((e.keyCode === 40 || e.keyCode === 83) && dy !== -1) {
        dx = 0;
        dy = 1;
    }
}

function startGame() {
    if (gameInterval) clearInterval(gameInterval);
    // 初始向右移动
    dx = 1;
    dy = 0;
    gameInterval = setInterval(drawGame, 100);
}

function drawGame() {
    moveSnake();
    
    if (checkGameOver()) {
        resetGame();
        return;
    }

    clearCanvas();
    drawFood();
    drawSnake();
}

function moveSnake() {
    const head = { x: snake[0].x + dx, y: snake[0].y + dy };
    snake.unshift(head);
    
    // 如果没有吃到食物，移除尾部（保持长度不变）
    // 吃到食物的逻辑在 checkFoodCollision 中处理（那里不会移除尾部，从而实现增长）
    if (!checkFoodCollision()) {
        snake.pop();
    }
}

function checkFoodCollision() {
    if (snake[0].x === food.x && snake[0].y === food.y) {
        score += 10;
        scoreElement.innerText = score;
        generateFood();
        return true; // 吃到食物，返回true
    }
    return false;
}

function generateFood() {
    // 随机生成食物位置，避免生成在蛇身上
    let newFood;
    while (true) {
        newFood = {
            x: Math.floor(Math.random() * tileCount),
            y: Math.floor(Math.random() * tileCount)
        };
        
        let onSnake = false;
        for (let part of snake) {
            if (part.x === newFood.x && part.y === newFood.y) {
                onSnake = true;
                break;
            }
        }
        if (!onSnake) break;
    }
    food = newFood;
}

function checkGameOver() {
    let gameOver = false;
    const head = snake[0];

    // 撞墙检测
    if (head.x < 0 || head.x >= tileCount || head.y < 0 || head.y >= tileCount) {
        gameOver = true;
    }

    // 撞自身检测 (从身体第二节开始检查)
    for (let i = 1; i < snake.length; i++) {
        if (head.x === snake[i].x && head.y === snake[i].y) {
            gameOver = true;
            break;
        }
    }

    return gameOver;
}

function resetGame() {
    clearInterval(gameInterval);
    alert('游戏结束! 你的得分是: ' + score);
    score = 0;
    scoreElement.innerText = score;
    snake = [{ x: 10, y: 10 }];
    dx = 0;
    dy = 0;
    isGameStarted = false;
    generateFood();
    clearCanvas();
    drawFood();
    drawSnake();
    // 绘制“按任意方向键开始”提示
    ctx.fillStyle = "black";
    ctx.font = "20px Arial";
    ctx.fillText("按方向键开始游戏", 120, 200);
}

function clearCanvas() {
    ctx.fillStyle = 'white'; // 背景色与CSS保持一致或互补
    ctx.fillRect(0, 0, canvas.width, canvas.height);
}

function drawSnake() {
    ctx.fillStyle = 'green';
    for (let i = 0; i < snake.length; i++) {
        // 头部颜色略深
        ctx.fillStyle = (i === 0) ? 'darkgreen' : 'green';
        ctx.fillRect(snake[i].x * gridSize, snake[i].y * gridSize, gridSize - 2, gridSize - 2);
    }
}

function drawFood() {
    ctx.fillStyle = 'red';
    ctx.fillRect(food.x * gridSize, food.y * gridSize, gridSize - 2, gridSize - 2);
}

// 初始画面
resetGame();