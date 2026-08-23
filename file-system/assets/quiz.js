/* ============================================================
   quiz.js — 可复用测验组件（复用自"编译过程的底层原理"教学区）
   用法：在 HTML 中放入 <div class="quiz">，
   每个 <div class="question" data-correct="n"> 中：
     <p class="qtext">题干</p>
     <button class="choice">选项</button> × N
     <p class="feedback">答案与解释</p>
   data-correct 为正确选项的索引（0 起）。
   点选后立即反馈正确/错误，并给出解释；可点击"重做"重置。
   ============================================================ */
(function () {
  function wireQuiz(quiz) {
    var questions = quiz.querySelectorAll('.question');
    questions.forEach(function (q) {
      var correctIdx = parseInt(q.getAttribute('data-correct'), 10);
      var choices = q.querySelectorAll('.choice');
      var answered = false;
      q.classList.remove('correct', 'wrong');

      choices.forEach(function (btn, i) {
        // 避免重复绑定（重置后）
        btn.onclick = function () {
          if (answered) return;
          answered = true;
          var isRight = (i === correctIdx);
          btn.classList.add(isRight ? 'correct' : 'wrong');
          q.classList.add(isRight ? 'correct' : 'wrong');
          choices.forEach(function (b) { b.disabled = true; });
          if (!isRight && choices[correctIdx]) {
            choices[correctIdx].classList.add('correct');
          }
        };
      });
    });

    var resetBtn = quiz.querySelector('.reset');
    if (resetBtn) {
      resetBtn.onclick = function () { wireQuiz(quiz); };
    }
  }

  function init() {
    document.querySelectorAll('.quiz').forEach(wireQuiz);
  }
  if (document.readyState === 'loading') {
    document.addEventListener('DOMContentLoaded', init);
  } else {
    init();
  }
})();
