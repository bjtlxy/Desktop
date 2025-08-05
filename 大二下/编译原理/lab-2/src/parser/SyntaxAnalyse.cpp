#include "SyntaxAnalyse.hpp"
#include "cstring"

extern ast::SyntaxTree syntax_tree;
void SyntaxAnalyseCompUnit(ast::compunit_syntax * &self, ast::compunit_syntax *compunit, ast::func_def_syntax *func_def)
{
    if(compunit){
        self = new ast::compunit_syntax;
        for(auto  i : compunit->global_defs){
            self->global_defs.emplace_back(std::shared_ptr<ast::func_def_syntax>(i));
        }
        self->global_defs.emplace_back(func_def);
    }else{
        self = new ast::compunit_syntax;
        self->global_defs.emplace_back(func_def);
    }
    syntax_tree.root = self;
}

void SyntaxAnalyseFuncDef(ast::func_def_syntax * &self, vartype var_type, char *Ident, ast::block_syntax *block)
{
    self = new ast::func_def_syntax;
    self->name = Ident;
    self->rettype = var_type;
    self->body = std::shared_ptr<ast::block_syntax>(block);
}

void SynataxAnalyseFuncType(vartype &self, char* type)
{
    self = ( !strcmp(type,"int") ? vartype::INT : vartype::VOID);
}

void SynataxAnalyseBlock(ast::block_syntax *&self, ast::block_syntax *block_items)
{
    self = new ast::block_syntax;
    if(block_items){
        for(auto  i : block_items->body){
            self->body.emplace_back(i);
        }
    }
}    

void SynataxAnalyseBlockItems(ast::block_syntax *&self, ast::block_syntax *block_items, ast::stmt_syntax *stmt)
{
    self = new ast::block_syntax;
    if(block_items && stmt){
        for(auto  i : block_items->body){
            self->body.emplace_back(i);
        }
        self->body.emplace_back(stmt);
    }else if(!stmt && !block_items){
        self = nullptr;
    }else {
        self->body.emplace_back(stmt);
    }
}

void SynataxAnalyseStmtReturn(ast::stmt_syntax *&self, ast::expr_syntax *exp)
{
    auto syntax = new ast::return_stmt_syntax;
    if(exp)
        syntax->exp = std::shared_ptr<ast::expr_syntax>(exp);
    self = static_cast<ast::stmt_syntax*>(syntax);
}

void SynataxAnalysePrimaryExpIntConst(ast::expr_syntax *&self, char *current_symbol)
{
    auto syntax = new ast::literal_syntax;
    syntax->intConst = std::stoi(current_symbol);
    self = static_cast<ast::expr_syntax*>(syntax);
}
//a-难度
void SynataxAnalyseStmtBlock(ast::stmt_syntax *&self, ast::block_syntax *block)
{
    self = static_cast<ast::stmt_syntax*>(block);
}

void SynataxAnalysePrimaryExpVar(ast::expr_syntax*& self, char* current_symbol)
{
    auto syntax = new ast::lval_syntax;
    syntax->name = current_symbol;
    syntax->restype = vartype::INT;
    self = static_cast<ast::expr_syntax*>(syntax);
}



void SynataxAnalyseVarDecl(ast::stmt_syntax*& self, ast::var_def_stmt_syntax* var_def, ast::var_decl_stmt_syntax* var_def_group)  
{
    auto syntax = new ast::var_decl_stmt_syntax;  // 创建新的变量声明语法节点
    if (var_def_group)  // 如果已有变量声明组
    {
        syntax->var_def_list = var_def_group->var_def_list;  // 复制已有的变量定义列表
    }
    syntax->var_def_list.insert(syntax->var_def_list.begin(), std::shared_ptr<ast::var_def_stmt_syntax>(var_def));  // 将新变量定义插入列表开头
    self = static_cast<ast::stmt_syntax*>(syntax);  // 转换为语句节点并赋值给输出参数
}  // 函数结束


void SynataxAnalyseVarDefGroup(ast::var_decl_stmt_syntax*& self, ast::var_def_stmt_syntax* var_def, ast::var_decl_stmt_syntax* var_def_group)  // 函数定义开始
{
    auto syntax = new ast::var_decl_stmt_syntax;  // 创建新的变量声明语法节点
    if (var_def_group)  // 如果已有变量声明组
    {
        syntax->var_def_list = var_def_group->var_def_list;  // 复制已有的变量定义列表
    }
    syntax->var_def_list.insert(syntax->var_def_list.begin(), std::shared_ptr<ast::var_def_stmt_syntax>(var_def));  // 将新变量定义插入列表开头
    self = syntax;  // 赋值给输出参数
}  // 函数结束


void SynataxAnalyseVarDef(ast::var_def_stmt_syntax*& self, char* ident, ast::expr_syntax* init)  
{
    auto syntax = new ast::var_def_stmt_syntax;  // 创建新的变量定义语法节点
    syntax->name = ident;  // 设置变量名称
    syntax->initializer = std::shared_ptr<ast::expr_syntax>(init);  // 设置初始化表达式
    self = syntax;  // 赋值给输出参数
}  // 函数结束


void SynataxAnalyseAddExp(ast::expr_syntax*& self, ast::expr_syntax* exp1, char* op, ast::expr_syntax* exp2)  
{
    auto syntax = new ast::binop_expr_syntax;  // 创建新的二元运算表达式节点
    syntax->lhs = std::shared_ptr<ast::expr_syntax>(exp1);  // 设置左操作数
    syntax->rhs = std::shared_ptr<ast::expr_syntax>(exp2);  // 设置右操作数
    std::string op_str = op;  // 转换操作符为字符串
    syntax->op = op_str == "+" ? binop::plus : binop::minus;  // 根据操作符设置运算类型
    syntax->restype = vartype::INT;  // 设置表达式结果为整型
    self = static_cast<ast::expr_syntax*>(syntax);  // 转换为表达式节点并赋值给输出参数
}  // 函数结束
//a难度

void SynataxAnalyseMulExp(ast::expr_syntax*& self, ast::expr_syntax* exp1, char* op, ast::expr_syntax* exp2)
{
    auto syntax = new ast::binop_expr_syntax;  // 创建二元运算表达式节点
    syntax->lhs = std::shared_ptr<ast::expr_syntax>(exp1);  // 设置左操作数
    syntax->rhs = std::shared_ptr<ast::expr_syntax>(exp2);  // 设置右操作数
    std::string op_str = op;  // 转换操作符为字符串
    syntax->op = op_str == "*" ? binop::multiply : binop::divide;  // 根据操作符设置运算类型
    syntax->restype = vartype::INT;  // 设置表达式结果为整型
    self = static_cast<ast::expr_syntax*>(syntax);  // 转换为表达式节点并赋值给输出参数
}


void SynataxAnalyseStmtAssign(ast::stmt_syntax*& self, ast::lval_syntax* target, ast::expr_syntax* value)
{
    auto syntax = new ast::assign_stmt_syntax;  // 创建赋值语句节点
    syntax->target = std::shared_ptr<ast::lval_syntax>(target);  // 设置赋值目标
    syntax->value = std::shared_ptr<ast::expr_syntax>(value);  // 设置赋值值
    self = static_cast<ast::stmt_syntax*>(syntax);  // 转换为语句节点并赋值给输出参数
}


void SynataxAnalyseLval(ast::lval_syntax*& self, char* ident)
{
    auto syntax = new ast::lval_syntax;  // 创建左值节点
    syntax->name = ident;  // 设置左值名称
    syntax->restype = vartype::INT;  // 设置左值类型为整型
    self = syntax;  // 赋值给输出参数
}
//a+难度

void SynataxAnalyseStmtIf(ast::stmt_syntax*& self, ast::expr_syntax* cond, ast::stmt_syntax* then_body, ast::stmt_syntax* else_body)
{
    auto syntax = new ast::if_stmt_syntax;  // 创建if语句节点
    syntax->pred = std::shared_ptr<ast::expr_syntax>(cond);  // 设置条件表达式
    syntax->then_body = std::shared_ptr<ast::stmt_syntax>(then_body);  // 设置then分支
    syntax->else_body = std::shared_ptr<ast::stmt_syntax>(else_body);  // 设置else分支
    self = static_cast<ast::stmt_syntax*>(syntax);  // 转换为语句节点并赋值给输出参数
}


void SynataxAnalyseLOrExp(ast::expr_syntax*& self, ast::expr_syntax* cond1, ast::expr_syntax* cond2)
{
    auto syntax = new ast::logic_cond_syntax;  // 创建逻辑条件表达式节点
    syntax->op = relop::op_or;  // 设置操作符为逻辑或
    syntax->lhs = std::shared_ptr<ast::expr_syntax>(cond1);  // 设置左操作数
    syntax->rhs = std::shared_ptr<ast::expr_syntax>(cond2);  // 设置右操作数
    self = syntax;  // 赋值给输出参数
}


void SynataxAnalyseLAndExp(ast::expr_syntax*& self, ast::expr_syntax* cond1, ast::expr_syntax* cond2)
{
    auto syntax = new ast::logic_cond_syntax;  // 创建逻辑条件表达式节点
    syntax->op = relop::op_and;  // 设置操作符为逻辑与
    syntax->lhs = std::shared_ptr<ast::expr_syntax>(cond1);  // 设置左操作数
    syntax->rhs = std::shared_ptr<ast::expr_syntax>(cond2);  // 设置右操作数
    self = syntax;  // 赋值给输出参数
}


void SynataxAnalyseEqExp(ast::expr_syntax*& self, ast::expr_syntax* cond1, char* op, ast::expr_syntax* cond2)
{
    auto syntax = new ast::rel_cond_syntax;  // 创建关系条件表达式节点
    std::string op_str = op;  // 转换操作符为字符串
    syntax->op = op_str == "==" ? relop::equal : relop::non_equal;  // 根据操作符设置关系类型
    syntax->lhs = std::shared_ptr<ast::expr_syntax>(cond1);  // 设置左操作数
    syntax->rhs = std::shared_ptr<ast::expr_syntax>(cond2);  // 设置右操作数
    self = syntax;  // 赋值给输出参数
}


void SynataxAnalyseRelExp(ast::expr_syntax*& self, ast::expr_syntax* cond1, char* op, ast::expr_syntax* exp)
{
    std::unordered_map<std::string, relop> mapping = {
        {"<",relop::less},
        {">",relop::greater},
        {"<=",relop::less_equal},
        {">=",relop::greater_equal}
    };  // 操作符到关系类型的映射表
    auto syntax = new ast::rel_cond_syntax;  // 创建关系条件表达式节点
    std::string op_str = op;  // 转换操作符为字符串
    syntax->op = mapping.at(op_str);  // 根据映射表设置关系类型
    syntax->lhs = std::shared_ptr<ast::expr_syntax>(cond1);  // 设置左操作数
    syntax->rhs = std::shared_ptr<ast::expr_syntax>(exp);  // 设置右操作数
    self = syntax;  // 赋值给输出参数
}


void SynataxAnalyseUnaryExp(ast::expr_syntax*& self, char* op, ast::expr_syntax* exp)
{
    auto syntax = new ast::unaryop_expr_syntax;  // 创建一元操作表达式节点
    syntax->rhs = std::shared_ptr<ast::expr_syntax>(exp);  // 设置操作数
    std::string op_str = op;  // 转换操作符为字符串
    if (op_str == "+") {
        syntax->op = unaryop::plus;  // 设置操作符为正号
    }
    else if (op_str == "-") {
        syntax->op = unaryop::minus;  // 设置操作符为负号
    }
    else if (op_str == "!") {
        syntax->op = unaryop::op_not;  // 设置操作符为逻辑非
    }
    else {
        throw std::runtime_error("Unsupported unary operator: " + op_str);  // 抛出异常：不支持的一元操作符
    }
    self = static_cast<ast::expr_syntax*>(syntax);  // 转换为表达式节点并赋值给输出参数
}
