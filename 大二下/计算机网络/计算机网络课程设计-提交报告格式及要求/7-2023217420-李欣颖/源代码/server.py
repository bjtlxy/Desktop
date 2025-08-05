import socket    #用于网络通信
import os        #操作系统相关操作
import threading  #多线程处理相关


class SimpleWebServer:
    def __init__(self, host='localhost', port=8080):
        self.host = host
        self.port = port
        self.server_socket = socket.socket(socket.AF_INET, socket.SOCK_STREAM)#创建socket对象
        self.server_socket.setsockopt(socket.SOL_SOCKET, socket.SO_REUSEADDR, 1)#允许端口重用
        self.base_dir = os.path.dirname(os.path.abspath(__file__))#设置服务器的根目录

    def start(self):
        self.server_socket.bind((self.host, self.port))#将服务器绑定到主机的端口
        self.server_socket.listen(5)#开始监听传入的连接请求
        print(f"Server started on http://{self.host}:{self.port}")#打印服务器的请求信息

        while True:
            client_socket, client_address = self.server_socket.accept()#接受客户端的连接
            print(f"Connection from {client_address}")#打印客户端的信息

            # 使用线程处理客户端请求
            thread = threading.Thread(
                target=self.handle_client,
                args=(client_socket,)
            )
            thread.start()#启动线程

    def handle_client(self, client_socket):
        print(f"线程{threading.get_ident()}开始处理请求")
        try:
            request_data = client_socket.recv(1024).decode('utf-8')#接受客户端的请求信息
            if not request_data:  # 检查空请求
                client_socket.close()#关闭连接
                return

            print(f"Request data:\n{request_data}")
            request_lines = request_data.split('\n')#按行分割
            if len(request_lines) == 0:
                client_socket.close()
                return

            request_line = request_lines[0].strip()  # 移除首尾空白字符
            if not request_line:  # 检查空请求行
                client_socket.close()
                return

            # 安全分割请求行
            parts = request_line.split()
            if len(parts) < 3:  # 确保包含方法、路径和协议
                response = "HTTP/1.1 400 Bad Request\r\n\r\n"
                client_socket.send(response.encode('utf-8'))
                client_socket.close()
                return

            method, path, _ = parts[:3]  # 只取前3部分

            if method == 'GET':
                self.handle_get_request(client_socket, path)
            else:
                response = "HTTP/1.1 405 Method Not Allowed\r\n\r\n"
                client_socket.send(response.encode('utf-8'))

        except Exception as e:
            print(f"Error handling request: {e}")
        finally:
            client_socket.close()

    def handle_get_request(self, client_socket, path):
        # 默认页面
        if path == '/':
            path = '/index.html'

        # 构建文件路径
        file_path = os.path.join(self.base_dir, path.lstrip('/'))#连接根目录和请求路径

        # 检查文件是否存在
        if os.path.isfile(file_path):
            # 读取文件内容
            with open(file_path, 'rb') as file:
                content = file.read()

            # 获取文件扩展名以确定Content-Type
            _, ext = os.path.splitext(file_path)
            content_type = self.get_content_type(ext)#获取MIME类型

            # 构建HTTP响应
            response = f"HTTP/1.1 200 OK\r\n"
            response += f"Content-Type: {content_type}\r\n"
            response += f"Content-Length: {len(content)}\r\n\r\n"

            # 发送响应头和内容
            client_socket.send(response.encode('utf-8') + content)
        else:
            # 文件不存在，返回404
            response = "HTTP/1.1 404 Not Found\r\n"
            response += "Content-Type: text/html\r\n\r\n"
            response += "<h1>404 Not Found</h1>"
            client_socket.send(response.encode('utf-8'))

    def get_content_type(self, ext):
        # 简单的MIME类型映射
        mime_types = {
            '.html': 'text/html',
            '.htm': 'text/html',
            '.txt': 'text/plain',
            '.css': 'text/css',
            '.js': 'application/javascript',
            '.jpg': 'image/jpeg',
            '.jpeg': 'image/jpeg',
            '.png': 'image/png',
            '.gif': 'image/gif',
            '.ico': 'image/x-icon'
        }
        return mime_types.get(ext.lower(), 'application/octet-stream')

    def stop(self):
        self.server_socket.close()
        print("Server stopped")


if __name__ == '__main__':
    server = SimpleWebServer(port=8080)
    try:
        server.start()
    except KeyboardInterrupt:
        server.stop()