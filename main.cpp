# Importando bibliotecas
import random
import os

# Criando tabuleiros
tabuleiro = [['~' for _ in range(10)] for _ in range(10)]
tab_game = [['~' for _ in range(10)] for _ in range(10)]
      
# Verificar a quantidade de acertos
def win():
  acertos = 0
  for linha in tabuleiro:
    for col in linha:  # Corrigido para iterar sobre as células na linha
      if col == 'X':
        acertos += 1
  if acertos == 17:  # 17 é o número total de acertos necessários
    print('Parabéns! Você ganhou')
    imprimir_tabuleiro(tab_game)  # Chamando função para imprimir o tabuleiro do jogo
    return True
  return False

# Função para imprimir o tabuleiro
def imprimir_tabuleiro(tab):
  print('   01  02  03  04  05  06  07  08  09  10')
  n = 1
  for linha in tab:
    print(f'{n:02}  '+'   '.join(linha))    # .Join junta os elementos de uma lista, nesse case, espaçados por '   '
    n += 1

# Função para verificar se a posição está livre
def posicao_livre(x, y, barco, vert_hor, direcao):
  if vert_hor == 0:  # Vertical
    if direcao == 0:  # Para cima
      for i in range(barco):
        if y - i < 0 or tab_game[x][y - i] != '~':  # Verificando se no alcance de onde sera colocado o barco já há um
          return False
    else:  # Para baixo
      for i in range(barco):
        if y + i >= 10 or tab_game[x][y + i] != '~':    # Verificando se no alcance de onde sera colocado o barco já há um
          return False
  else:  # Horizontal
    if direcao == 0:  # Para direita
      for i in range(barco):
        if x + i >= 10 or tab_game[x + i][y] != '~':    # Verificando se no alcance de onde sera colocado o barco já há um
          return False
    else:  # Para esquerda
      for i in range(barco):
        if x - i < 0 or tab_game[x - i][y] != '~':  # Verificando se no alcance de onde sera colocado o barco já há um
          return False
  return True

# Função para criar barcos
def criar_barcos(barco):
  colocado = False        # Definindo 'colocado' como falso para a função rodar até ser verdadeiro (Colocado)
  while not colocado:
    x = random.randint(0, 9)
    y = random.randint(0, 9)
    vert_hor = random.randint(0, 1)
    direcao = random.randint(0, 1)
    if posicao_livre(x, y, barco, vert_hor, direcao):
      if vert_hor == 0:  # Vertical
        if direcao == 0:  # Para cima
          for i in range(barco):
            tab_game[x][y - i] = '/'
        else:  # Para baixo
              for i in range(barco):
                tab_game[x][y + i] = '/'
      else:  # Horizontal
        if direcao == 0:  # Para direita
          for i in range(barco):
            tab_game[x + i][y] = '/'
          else:  # Para esquerda
            for i in range(barco):
              tab_game[x - i][y] = '/'
      colocado = True

# Função para limpar o terminal
def clear_terminal():
  os.system('cls')

# Função para verificação se acertou os barcos
def verificacao(x, y):
  if tab_game[x][y] == '/':
    tabuleiro[x][y] = 'X'
    print('ACERTOU O ALVO')
  else:
    tabuleiro[x][y] = 'O'
    print('ERROU O ALVO')

def main():
  nivel = int(input('Escolha uma dificuldade: \n1. Muito fácil\n2. Fácil\n3. Médio\n4. Dificil\n5. Hard\n'))
  match nivel:
    case 1:
      nivel = 75
    case 2:
      nivel = 65
    case 3:
      nivel = 55
    case 4:
      nivel = 45
    case 5:
      nivel = 35

  clear_terminal()
  imprimir_tabuleiro(tabuleiro)
  barcos = [2, 3, 3, 4, 5]
    
  for barco in barcos:
    criar_barcos(barco)
  jogadas = 0
    
  while jogadas < nivel:  # Ajustado para < em vez de <=
    print(f'Jogadas restantes: {nivel - jogadas}')
    try:
      x = int(input('Digite a coordenada X: '))
      y = int(input('Digite a coordenada Y: '))
    except ValueError:
      print("Digite valores válidos.")
      continue
        
    if x < 1 or x > 10 or y < 1 or y > 10:
      print('Coordenadas inválidas. As coordenadas devem estar entre 1 e 10.')
      continue
        
    if tabuleiro[x - 1][y - 1] != '~':
      print('Essa posição já foi jogada. Tente outra coordenada.')
      continue
        
    clear_terminal()
    verificacao(x - 1, y - 1)
    imprimir_tabuleiro(tabuleiro)
        
    if win():
      print('Parabéns, você venceu!')
      break
        
    jogadas += 1

    if jogadas == nivel and not win():
      clear_terminal()
      print('Que pena, não foi dessa vez!')
      imprimir_tabuleiro(tab_game)  # Mostrando o tabuleiro final do jogo
        
if __name__ == "__main__":
    main()